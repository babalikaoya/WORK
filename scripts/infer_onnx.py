#!/usr/bin/env python
"""ONNX Runtime 推理脚本 - C++推理的后端"""
import sys
import os
import json
import time
import argparse
import numpy as np
from pathlib import Path

# UTF-8 编码
if sys.platform == 'win32':
    sys.stdout.reconfigure(encoding='utf-8') if hasattr(sys.stdout, 'reconfigure') else None
os.environ.setdefault('PYTHONIOENCODING', 'utf-8')
os.environ.setdefault('PYTHONUTF8', '1')

JSON_START = "<<<JSON_START>>>"
JSON_END = "<<<JSON_END>>>"

# YOLOv8 默认类别名
DEFAULT_NAMES = {
    0: 'person', 1: 'bicycle', 2: 'car', 3: 'motorcycle', 4: 'airplane',
    5: 'bus', 6: 'train', 7: 'truck', 8: 'boat', 9: 'traffic light',
    10: 'fire hydrant', 11: 'stop sign', 12: 'parking meter', 13: 'bench',
    14: 'bird', 15: 'cat', 16: 'dog', 17: 'horse', 18: 'sheep', 19: 'cow',
    20: 'elephant', 21: 'bear', 22: 'zebra', 23: 'giraffe', 24: 'backpack',
    25: 'umbrella', 26: 'handbag', 27: 'tie', 28: 'suitcase', 29: 'frisbee',
    30: 'skis', 31: 'snowboard', 32: 'sports ball', 33: 'kite',
    34: 'baseball bat', 35: 'baseball glove', 36: 'skateboard', 37: 'surfboard',
    38: 'tennis racket', 39: 'bottle', 40: 'wine glass', 41: 'cup', 42: 'fork',
    43: 'knife', 44: 'spoon', 45: 'bowl', 46: 'banana', 47: 'apple',
    48: 'sandwich', 49: 'orange', 50: 'broccoli', 51: 'carrot', 52: 'hot dog',
    53: 'pizza', 54: 'donut', 55: 'cake', 56: 'chair', 57: 'couch',
    58: 'potted plant', 59: 'bed', 60: 'dining table', 61: 'toilet', 62: 'tv',
    63: 'laptop', 64: 'mouse', 65: 'remote', 66: 'keyboard', 67: 'cell phone',
    68: 'microwave', 69: 'oven', 70: 'toaster', 71: 'sink', 72: 'refrigerator',
    73: 'book', 74: 'clock', 75: 'vase', 76: 'scissors', 77: 'teddy bear',
    78: 'hair drier', 79: 'toothbrush'
}


def letterbox(img, new_shape=(640, 640), color=(114, 114, 114)):
    """Resize并加padding保持宽高比"""
    import cv2
    shape = img.shape[:2]
    r = min(new_shape[0] / shape[0], new_shape[1] / shape[1])
    new_unpad = (int(round(shape[1] * r)), int(round(shape[0] * r)))
    dw, dh = new_shape[1] - new_unpad[0], new_shape[0] - new_unpad[1]
    dw, dh = dw // 2, dh // 2
    img = cv2.resize(img, new_unpad, interpolation=cv2.INTER_LINEAR)
    top, bottom = dh, new_shape[0] - new_unpad[1] - dh
    left, right = dw, new_shape[1] - new_unpad[0] - dw
    img = cv2.copyMakeBorder(img, top, bottom, left, right, cv2.BORDER_CONSTANT, value=color)
    return img, (r, r), (dw, dh)


def nms(boxes, scores, iou_thresh=0.45):
    """非极大值抑制"""
    import cv2
    if len(boxes) == 0:
        return []
    # boxes: [x1, y1, x2, y2]
    x1 = boxes[:, 0]; y1 = boxes[:, 1]; x2 = boxes[:, 2]; y2 = boxes[:, 3]
    areas = (x2 - x1 + 1) * (y2 - y1 + 1)
    order = scores.argsort()[::-1]
    keep = []
    while order.size > 0:
        i = order[0]
        keep.append(i)
        xx1 = np.maximum(x1[i], x1[order[1:]])
        yy1 = np.maximum(y1[i], y1[order[1:]])
        xx2 = np.minimum(x2[i], x2[order[1:]])
        yy2 = np.minimum(y2[i], y2[order[1:]])
        w = np.maximum(0.0, xx2 - xx1 + 1)
        h = np.maximum(0.0, yy2 - yy1 + 1)
        inter = w * h
        ovr = inter / (areas[i] + areas[order[1:]] - inter)
        inds = np.where(ovr <= iou_thresh)[0]
        order = order[inds + 1]
    return keep


def main():
    parser = argparse.ArgumentParser(description='ONNX Runtime Inference')
    parser.add_argument('--model', required=True, help='ONNX model path')
    parser.add_argument('--image', required=True, help='Input image path')
    parser.add_argument('--conf', type=float, default=0.25)
    parser.add_argument('--iou', type=float, default=0.45)
    args = parser.parse_args()

    t0 = time.time()

    try:
        import onnxruntime as ort
        import cv2
    except ImportError as e:
        print(JSON_START)
        json.dump({"error": f"Missing dependency: {e}. Install: pip install onnxruntime opencv-python numpy",
                   "detections": [], "count": 0, "time_ms": 0}, sys.stdout)
        print(JSON_END, flush=True)
        sys.exit(1)

    # 加载 ONNX 模型
    if not os.path.exists(args.model):
        print(JSON_START)
        json.dump({"error": f"Model not found: {args.model}", "detections": [], "count": 0, "time_ms": 0}, sys.stdout)
        print(JSON_END, flush=True)
        sys.exit(1)

    sess = ort.InferenceSession(args.model, providers=['CPUExecutionProvider'])
    input_name = sess.get_inputs()[0].name
    input_shape = sess.get_inputs()[0].shape  # [1, 3, H, W]
    imgsz = int(input_shape[2]) if input_shape[2] else 640

    # 读取图像
    img = cv2.imread(args.image)
    if img is None:
        print(JSON_START)
        json.dump({"error": f"Cannot read image: {args.image}", "detections": [], "count": 0, "time_ms": 0}, sys.stdout)
        print(JSON_END, flush=True)
        sys.exit(1)

    orig_h, orig_w = img.shape[:2]
    # 预处理: letterbox + normalize
    processed, ratio, pad = letterbox(img, (imgsz, imgsz))
    processed = processed[:, :, ::-1]  # BGR → RGB
    processed = processed.transpose(2, 0, 1)  # HWC → CHW
    processed = np.ascontiguousarray(processed, dtype=np.float32) / 255.0
    processed = np.expand_dims(processed, axis=0)

    # 推理
    t_infer = time.time()
    outputs = sess.run(None, {input_name: processed})
    t_infer_end = time.time()

    # 后处理 (YOLOv8 ONNX: [1, 84, 8400])
    output = outputs[0]
    output = np.squeeze(output)  # [84, 8400]

    # 转置为 [8400, 84]
    if output.shape[0] == 84 and output.shape[1] > 84:
        output = output.T  # [8400, 84]

    boxes_list = []
    scores_list = []
    cls_ids_list = []

    for i in range(output.shape[0]):
        row = output[i]
        cx, cy, w, h = row[0:4]
        conf = row[4:].max()
        cls_id = int(row[4:].argmax())
        if conf < args.conf:
            continue

        # 还原坐标
        cx = (cx - pad[0]) / ratio[0]
        cy = (cy - pad[1]) / ratio[1]
        w = w / ratio[0]
        h = h / ratio[1]
        x1 = cx - w / 2
        y1 = cy - h / 2
        x2 = cx + w / 2
        y2 = cy + h / 2

        x1 = max(0, min(x1, orig_w))
        y1 = max(0, min(y1, orig_h))
        x2 = max(0, min(x2, orig_w))
        y2 = max(0, min(y2, orig_h))

        boxes_list.append([x1, y1, x2, y2])
        scores_list.append(float(conf))
        cls_ids_list.append(cls_id)

    # NMS
    keep = nms(np.array(boxes_list), np.array(scores_list), args.iou) if boxes_list else []

    detections = []
    for idx in keep:
        x1, y1, x2, y2 = boxes_list[idx]
        detections.append({
            "class": DEFAULT_NAMES.get(cls_ids_list[idx], f"class_{cls_ids_list[idx]}"),
            "confidence": round(scores_list[idx], 4),
            "bbox": [int(x1), int(y1), int(x2), int(y2)]
        })

    elapsed_ms = int((time.time() - t0) * 1000)

    print(JSON_START)
    print(json.dumps({
        "detections": detections,
        "count": len(detections),
        "annotated_image": args.image,
        "time_ms": elapsed_ms
    }, ensure_ascii=False))
    print(JSON_END, flush=True)


if __name__ == '__main__':
    main()
