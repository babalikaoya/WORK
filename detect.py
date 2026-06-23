import sys
import json
import warnings
import logging
from pathlib import Path
from ultralytics import YOLO

# 禁用日志
logging.getLogger('ultralytics').setLevel(logging.ERROR)
warnings.filterwarnings('ignore')

DEFAULT_MODEL = r"D:\PythonProject\data\runs\detect\smoking_v2\weights\best.pt"


def detect(image_path, model_path=None, save_path=None, conf=0.25):
    model_path = model_path or DEFAULT_MODEL

    model = YOLO(model_path, verbose=False)
    results = model(image_path, conf=conf, verbose=False)
    result = results[0]

    if save_path:
        result.save(filename=save_path)

    detections = []
    for box in result.boxes:
        cls_id = int(box.cls)
        conf_val = float(box.conf)
        name = result.names[cls_id]
        xyxy = box.xyxy[0].tolist()

        detections.append({
            "class": name,
            "confidence": round(conf_val, 4),
            "bbox": [int(x) for x in xyxy]
        })

    output = {
        "detections": detections,
        "count": len(detections),
        "annotated_image": save_path if save_path else ""
    }

    print(json.dumps(output, ensure_ascii=False), flush=True)


if __name__ == "__main__":
    if len(sys.argv) < 2:
        print(json.dumps({"error": "Usage: detect.py <image> [model] [save] [conf]"}))
        sys.exit(1)

    detect(
        sys.argv[1],
        sys.argv[2] if len(sys.argv) > 2 else None,
        sys.argv[3] if len(sys.argv) > 3 else None,
        float(sys.argv[4]) if len(sys.argv) > 4 else 0.25
    )