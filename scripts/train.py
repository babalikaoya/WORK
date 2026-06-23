#!/usr/bin/env python
"""训练脚本 - 由 TrainManager 通过 QProcess 调用"""
import sys
import os
import argparse
import warnings
import logging
from pathlib import Path
from ultralytics import YOLO

# 禁用 ultralytics 内部日志（让输出清晰）
logging.getLogger('ultralytics').setLevel(logging.WARNING)
warnings.filterwarnings('ignore')

# 强制 stdout/stderr 无缓冲（确保 QProcess 能实时读取）
sys.stdout.reconfigure(line_buffering=True) if hasattr(sys.stdout, 'reconfigure') else None
sys.stderr.reconfigure(line_buffering=True) if hasattr(sys.stderr, 'reconfigure') else None
os.environ['PYTHONUNBUFFERED'] = '1'

# 禁用 tqdm 进度条（在 QProcess 管道中会产生大量 \r 垃圾字符）
os.environ['TQDM_DISABLE'] = '1'


def main():
    print("=" * 60, flush=True)
    print("  YOLOv8 训练脚本 v2.0", flush=True)
    print("=" * 60, flush=True)

    parser = argparse.ArgumentParser(description='YOLO 训练脚本')
    parser.add_argument('--data', required=True, help='data.yaml 路径')
    parser.add_argument('--model', required=True, help='预训练模型路径')
    parser.add_argument('--epochs', type=int, default=100)
    parser.add_argument('--batch', type=int, default=8)
    parser.add_argument('--imgsz', type=int, default=640)
    parser.add_argument('--lr', type=float, default=0.001)
    parser.add_argument('--optimizer', default='Adam', choices=['SGD', 'Adam', 'AdamW', 'RMSprop'])
    parser.add_argument('--device', default='0')
    parser.add_argument('--workers', type=int, default=4)
    parser.add_argument('--project', default=None)
    args = parser.parse_args()

    print(f"训练配置:", flush=True)
    print(f"  data:      {args.data}", flush=True)
    print(f"  model:     {args.model}", flush=True)
    print(f"  epochs:    {args.epochs}", flush=True)
    print(f"  batch:     {args.batch}", flush=True)
    print(f"  imgsz:     {args.imgsz}", flush=True)
    print(f"  lr:        {args.lr}", flush=True)
    print(f"  optimizer: {args.optimizer}", flush=True)
    print(f"  device:    {args.device}", flush=True)
    print(f"  workers:   {args.workers}", flush=True)
    if args.project:
        print(f"  project:   {args.project}", flush=True)
    print("-" * 60, flush=True)

    # 检查数据文件
    if not os.path.exists(args.data):
        print(f"❌ 错误: data.yaml 不存在: {args.data}", flush=True)
        sys.exit(1)

    print("加载模型...", flush=True)
    try:
        model = YOLO(args.model)
    except Exception as e:
        print(f"❌ 加载模型失败: {e}", flush=True)
        sys.exit(1)

    print(f"模型加载成功，开始训练...", flush=True)
    print("-" * 60, flush=True)

    try:
        results = model.train(
            data=args.data,
            epochs=args.epochs,
            batch=args.batch,
            imgsz=args.imgsz,
            lr0=args.lr,
            optimizer=args.optimizer,
            device=args.device,
            workers=args.workers,
            project=args.project,
            verbose=True,
        )
    except Exception as e:
        print(f"❌ 训练异常: {e}", flush=True)
        import traceback
        traceback.print_exc()
        sys.exit(1)

    print("", flush=True)
    print("=" * 60, flush=True)
    print("<<<TRAIN_DONE>>>", flush=True)
    print("=" * 60, flush=True)


if __name__ == '__main__':
    main()


if __name__ == '__main__':
    main()
