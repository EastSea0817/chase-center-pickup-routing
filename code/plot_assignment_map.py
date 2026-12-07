# plot_assignment_map.py
# Drawing only (Python + matplotlib), like plot_benchmark.py.
# Draws the walking routes of our assignment (assignment.csv from ./main) on the 2 km map.
# The route shapes are re-traced here with a small Python shortest-path search just to draw them;
# the script prints each route length next to the C++ result so you can see they match.
# All algorithms we present (heap, Dijkstra, assignment) are in our C++ code.
# Run: python3 plot_assignment_map.py   ->  assignment_map.png
import csv, math, heapq
import matplotlib; matplotlib.use("Agg")
import matplotlib.pyplot as plt
D="./"; C="./"  # run in the folder with nodes_2000m.csv, edges_2000m.csv, points.csv, assignment.csv
nodes={}
for r in csv.DictReader(open(D+"nodes_2000m.csv")): nodes[int(r["id"])]=(float(r["lat"]),float(r["lon"]))
adj={i:[] for i in nodes}; edges=[]
for r in csv.DictReader(open(D+"edges_2000m.csv")):
    a,b,w=int(r["from"]),int(r["to"]),float(r["length_m"])
    if a==b: continue
    adj[a].append((b,w)); adj[b].append((a,w)); edges.append((a,b))
def hav(p,q):
    R=6371000; la1,lo1,la2,lo2=map(math.radians,(p[0],p[1],q[0],q[1]))
    return 2*R*math.asin(math.sqrt(math.sin((la2-la1)/2)**2+math.cos(la1)*math.cos(la2)*math.sin((lo2-lo1)/2)**2))
pts=list(csv.DictReader(open(C+"points.csv")))
snap={p["name"]:min(nodes,key=lambda v:hav(nodes[v],(float(p["lat"]),float(p["lon"])))) for p in pts}
def dij(s):
    d={s:0};prev={};pq=[(0,s)]
    while pq:
        du,u=heapq.heappop(pq)
        if du>d[u]:continue
        for v,w in adj[u]:
            if du+w<d.get(v,1e18): d[v]=du+w;prev[v]=u;heapq.heappush(pq,(d[v],v))
    return d,prev
asg=list(csv.DictReader(open(C+"assignment.csv")))
res={}
for g in ["Gate_West","Gate_East"]: res[g]=dij(snap[g])
for a in asg:
    d,_=res[a["exit"]]; print(f'{a["exit"]:10} {a["pickup"]:24} drawn {d[snap[a["pickup"]]]:.1f} m   C++ {a["walk_m"]} m')
# plot
lat0=37.7670; kx=math.cos(math.radians(lat0))
fig,ax=plt.subplots(figsize=(7.9,10),dpi=200)
fig.patch.set_facecolor("#F6F4EF"); ax.set_facecolor("#F6F4EF")
xmin,xmax,ymin,ymax=-122.3935,-122.3835,37.7625,37.7725
for a,b in edges:
    (y1,x1),(y2,x2)=nodes[a],nodes[b]
    if (xmin-.002<x1<xmax+.002 and ymin-.002<y1<ymax+.002):
        ax.plot([x1,x2],[y1,y2],color="#C9C4B8",lw=0.8,zorder=1)
col={"Gate_West":"#1F5FA8","Gate_East":"#D2691E"}
people={a["pickup"]:0 for a in asg}
for a in asg:
    d,prev=res[a["exit"]]; t=snap[a["pickup"]]; path=[t]
    while path[-1]!=snap[a["exit"]]: path.append(prev[path[-1]])
    xs=[nodes[v][1] for v in path]; ys=[nodes[v][0] for v in path]
    off=0.00004 if a["exit"]=="Gate_West" else -0.00004
    ax.plot([x+off for x in xs],[y+off for y in ys],color=col[a["exit"]],lw=1.5+int(a["people"])/600,alpha=0.85,solid_capstyle="round",zorder=3)
for p in pts:
    x,y=float(p["lon"]),float(p["lat"])
    if p["type"]=="exit":
        ax.scatter(x,y,s=420,marker="s",color=col[p["name"]],edgecolor="#1A1F2B",lw=2,zorder=5)
    else:
        ax.scatter(x,y,s=380,color="#FBFBF8",edgecolor="#1A1F2B",lw=2.5,zorder=5)
ax.set_xlim(xmin,xmax); ax.set_ylim(ymin,ymax); ax.set_aspect(1/kx); ax.axis("off")
plt.subplots_adjust(0,0,1,1)
plt.savefig("assignment_map.png",facecolor=fig.get_facecolor())
print("Saved assignment_map.png")
