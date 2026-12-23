"""Play the Great Lakes map thousands of times with computer players and print who wins.

Needs Python 3 and a C++ compiler (g++).
    python3 run.py                 quick check, about 2,000 games
    python3 run.py --games 24000   the size used for the numbers on the map page
"""
import argparse, os, subprocess
HERE = os.path.dirname(os.path.abspath(__file__))
POWERS = ["Chicago", "Wisconsin", "Minnesota", "Michigan", "Ohio", "Toronto", "Buffalo", "Thunder Bay"]
# Three kinds of player, from cautious to aggressive (CW = respect for enemy units, AG = appetite for centers).
STYLES = [{"CW": "8", "AG": "1"}, {"CW": "4", "AG": "1.6"}, {"CW": "6", "AG": ".7"}]

a = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
a.add_argument("--games", type=int, default=2000, help="games per column")
a.add_argument("--board", default=os.path.join(HERE, "great-lakes.txt"))
a = a.parse_args()

exe = os.path.join(HERE, "simulator")
if not os.path.exists(exe) or os.path.getmtime(exe) < os.path.getmtime(os.path.join(HERE, "simulator.cpp")):
    print("Compiling the simulator...")
    subprocess.run(["g++", "-O3", "-o", exe, os.path.join(HERE, "simulator.cpp")], check=True)
board = open(a.board).read()

def column(**rules):
    """First-place share for each power, averaged over the three styles of player."""
    total = [0.0] * 8
    for i, style in enumerate(STYLES):
        # CV/CS: convoys on, and fleets may convoy and support in the same turn. 10 = years per game.
        env = {**os.environ, "CV": "1", "CS": "1", **style, **rules}
        out = subprocess.run([exe, str(max(1, a.games // 3)), "10", str(100 + i), "a,b,c,d,e,f,g,h"],
                             input=board, env=env, capture_output=True, text=True, check=True).stdout.split("\n")
        for p in range(8):
            total[p] += float(out[2 + p].split()[5]) / 3
    return total

# AL=1: random pairs of allies that switch every two years. FL=1: nobody gangs up on the leader.
cols = [("Switching allies", column(AL="1")), ("No allies", column()), ("Nobody stops the leader", column(AL="1", FL="1"))]
print("\nHow often each power finishes first (an even share is 12.5%)\n")
print(f"{'':13s}" + "".join(f"{name:>26s}" for name, _ in cols))
for p, name in enumerate(POWERS):
    print(f"{name:13s}" + "".join(f"{v[p]:25.1f}%" for _, v in cols))
