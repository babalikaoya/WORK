#!/usr/bin/env python
"""Python推理脚本 - 由 InferenceManager 通过 QProcess 调用"""
import sys
import os
import json
import argparse
import time
import warnings
import logging
from pathlib import Path

# ====== 编码修复：强制 UTF-8 ======
if sys.platform == 'win32':
    # Windows 控制台默认 GBK，但 QProcess 管道期望 UTF-8
    sys.stdout.reconfigure(encoding='utf-8') if hasattr(sys.stdout, 'reconfigure') else None
    sys.stderr.reconfigure(encoding='utf-8') if hasattr(sys.stderr, 'reconfigure') else None
os.environ.setdefault('PYTHONIOENCODING', 'utf-8')
os.environ.setdefault('PYTHONUTF8', '1')

from ultralytics import YOLO

logging.getLogger('ultralytics').setLevel(logging.ERROR)
warnings.filterwarnings('ignore')

JSON_START = "<<<JSON_START>>>"
JSON_END = "<<<JSON_END>>>"


def main():
    try:
        parser = argparse.ArgumentParser(description='YOLO Inference')
        parser.add_argument('--image', required=True)
        parser.add_argument('--model', required=True)
        parser.add_argument('--conf', type=float, default=0.25)
        parser.add_argument('--iou', type=float, default=0.45)
        parser.add_argument('--save', default=None)
        args = parser.parse_args()

        t0 = time.time()
        model = YOLO(args.model, verbose=False)
        results = model(args.image, conf=args.conf, iou=args.iou, verbose=False)
        result = results[0]

        save_path = args.save or str(Path(os.environ.get('TEMP', '/tmp')) / "detect_result.jpg")
        result.save(filename=save_path)

        detections = []
        if result.boxes is not None:
            for box in result.boxes:
                cls_id = int(box.cls)
                conf_val = float(box.conf)
                name = str(result.names.get(cls_id, "unknown"))
                xyxy = box.xyxy[0].tolist()
                # 确保 bbox 坐标有效
                x1, y1, x2, y2 = [max(0, int(v)) for v in xyxy[:4]]
                detections.append({
                    "class": name,
                    "confidence": round(conf_val, 4),
                    "bbox": [x1, y1, x2, y2]
                })

        elapsed_ms = int((time.time() - t0) * 1000)
        output = {
            "detections": detections,
            "count": len(detections),
            "annotated_image": str(save_path),
            "time_ms": elapsed_ms
        }

        print(JSON_START, flush=True)
        print(json.dumps(output, ensure_ascii=False), flush=True)
        print(JSON_END, flush=True)

    except Exception as e:
        print(JSON_START)
        json.dump({"error": str(e), "detections": [], "count": 0, "time_ms": 0}, sys.stdout)
        print(JSON_END, flush=True)
        sys.exit(1)


if __name__ == '__main__':
    main()
