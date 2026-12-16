import argparse,json
from pathlib import Path
import cv2

def main():
 p=argparse.ArgumentParser(description="Read video metadata for offline martial reference analysis");p.add_argument("video",type=Path);p.add_argument("--output",type=Path,default=Path("data/styles_and_techniques.json"));a=p.parse_args()
 cap=cv2.VideoCapture(str(a.video));frames=int(cap.get(cv2.CAP_PROP_FRAME_COUNT));fps=cap.get(cv2.CAP_PROP_FPS);cap.release()
 result={"source":a.video.name,"frame_count":frames,"fps":fps,"analysis_status":"pose model not configured","telemetry":[]};a.output.parent.mkdir(parents=True,exist_ok=True);a.output.write_text(json.dumps(result,indent=2),encoding="utf-8")
if __name__=="__main__":main()
