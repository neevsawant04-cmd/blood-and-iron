import argparse,concurrent.futures,json,random

def simulate(seed):
 r=random.Random(seed); a=100.0; b=100.0
 while a>0 and b>0:
  b-=r.uniform(8,22) if r.random()<.58 else 0
  if b>0:a-=r.uniform(6,18) if r.random()<.4 else 0
 return {"seed":seed,"winner":"fighter_a" if a>0 else "fighter_b","remaining_stamina":max(a,b)}
def main():
 p=argparse.ArgumentParser();p.add_argument("--runs",type=int,default=10000);p.add_argument("--workers",type=int,default=16);p.add_argument("--output",default="balance_results.json");x=p.parse_args()
 with concurrent.futures.ProcessPoolExecutor(max_workers=x.workers) as pool:r=list(pool.map(simulate,range(x.runs)))
 with open(x.output,"w",encoding="utf-8") as f:json.dump({"runs":len(r),"worker_count":x.workers,"wins_a":sum(i["winner"]=="fighter_a" for i in r)},f,indent=2)
if __name__=="__main__":main()
