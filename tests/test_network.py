import subprocess, time, re
edges=[(r,c,r,c+1) for r in range(5) for c in range(5)]+[(r,c,r+1,c) for r in range(4) for c in range(6)]
used=set(); claimed=set(); scores=[0,0]; moves=[[],[]]; player=0
for e in edges:
    moves[player].append(' '.join(map(str,e)))
    used.add(e); n=0
    for r in range(4):
        for c in range(5):
            if (r,c) not in claimed and {(r,c,r,c+1),(r+1,c,r+1,c+1),(r,c,r+1,c),(r,c+1,r+1,c+1)} <= used:
                claimed.add((r,c)); n+=1
    scores[player]+=n
    if not n: player=1-player
with open('tests/host.log','w') as a, open('tests/client.log','w') as b:
    host=subprocess.Popen(['./dotsandboxes'],stdin=subprocess.PIPE,stdout=a,stderr=subprocess.STDOUT,text=True)
    host.stdin.write('3\n'+'\n'.join(moves[0])+'\n'); host.stdin.flush()
    time.sleep(.3)
    client=subprocess.Popen(['./dotsandboxes'],stdin=subprocess.PIPE,stdout=b,stderr=subprocess.STDOUT,text=True)
    client.stdin.write('4\n127.0.0.1\n'+'\n'.join(moves[1])+'\n'); client.stdin.flush()
    try:
        assert host.wait(timeout=10)==0
        assert client.wait(timeout=10)==0
    finally:
        for p in (host,client):
            if p.poll() is None: p.kill(); p.wait()
for path in ('tests/host.log','tests/client.log'):
    data=open(path).read(); assert f'FINAL SCORE\nPlayer A: {scores[0]}\nPlayer B: {scores[1]}' in data
print('PASS: 49 moves, all 20 boxes, matching final scores:',scores)
