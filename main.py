import sys
import time

sys.setrecursionlimit(10000)


def now_ms():
    return time.perf_counter() * 1000.0


# ---------- a) Binary Tree Traversals ----------
class Node:
    __slots__ = ("val", "left", "right")

    def __init__(self, val, left=None, right=None):
        self.val = val
        self.left = left
        self.right = right


def build_balanced(lo, hi):
    if lo > hi:
        return None
    mid = lo + (hi - lo) // 2
    return Node(mid, build_balanced(lo, mid - 1), build_balanced(mid + 1, hi))


def preorder_list(node, out):
    if node is None:
        return
    out.append(node.val)
    preorder_list(node.left, out)
    preorder_list(node.right, out)


def inorder_list(node, out):
    if node is None:
        return
    inorder_list(node.left, out)
    out.append(node.val)
    inorder_list(node.right, out)


def postorder_list(node, out):
    if node is None:
        return
    postorder_list(node.left, out)
    postorder_list(node.right, out)
    out.append(node.val)


def sum_preorder(node, acc=0):
    if node is None:
        return acc
    acc += node.val
    acc = sum_preorder(node.left, acc)
    return sum_preorder(node.right, acc)


def sum_inorder(node, acc=0):
    if node is None:
        return acc
    acc = sum_inorder(node.left, acc)
    acc += node.val
    return sum_inorder(node.right, acc)


def sum_postorder(node, acc=0):
    if node is None:
        return acc
    acc = sum_postorder(node.left, acc)
    acc = sum_postorder(node.right, acc)
    return acc + node.val


# ---------- b) Cycle Detection ----------
def has_cycle_undirected(adj):
    n = len(adj)
    vis = [False] * n

    def dfs(u, parent):
        vis[u] = True
        for v in adj[u]:
            if not vis[v]:
                if dfs(v, u):
                    return True
            elif v != parent:
                return True
        return False

    for i in range(n):
        if not vis[i] and dfs(i, -1):
            return True
    return False


def has_cycle_directed(adj):
    n = len(adj)
    state = [0] * n  # 0=unvisited, 1=visiting, 2=finished

    def dfs(u):
        state[u] = 1
        for v in adj[u]:
            if state[v] == 1:
                return True
            if state[v] == 0 and dfs(v):
                return True
        state[u] = 2
        return False

    for i in range(n):
        if state[i] == 0 and dfs(i):
            return True
    return False


# ---------- c) Topological Sort (DFS) ----------
def topo_sort(adj):
    n = len(adj)
    state = [0] * n
    order = [0] * n
    pos = n

    def dfs(u):
        nonlocal pos
        state[u] = 1
        for v in adj[u]:
            if state[v] == 1:
                return False
            if state[v] == 0 and not dfs(v):
                return False
        state[u] = 2
        pos -= 1
        order[pos] = u
        return True

    for i in range(n):
        if state[i] == 0 and not dfs(i):
            return None
    return order


# ---------- d) All Simple Paths Between Two Nodes ----------
def all_paths_dfs(adj, start, target, show=False):
    on_path = [False] * len(adj)
    path = []
    count = 0

    def dfs(u):
        nonlocal count
        on_path[u] = True
        path.append(u)
        if u == target:
            count += 1
            if show:
                print("  " + " -> ".join(str(x) for x in path))
        else:
            for v in adj[u]:
                if not on_path[v]:
                    dfs(v)
        path.pop()
        on_path[u] = False

    dfs(start)
    return count


# ---------- e) Flood Fill (DFS + Color Simulation) ----------
COLORS = {
    0: "\033[40m..\033[0m",
    1: "\033[47m\033[30m##\033[0m",
    2: "\033[44m\033[97mBB\033[0m",
    3: "\033[42m\033[30mGG\033[0m",
    4: "\033[41m\033[97mRR\033[0m",
    5: "\033[43m\033[30mYY\033[0m",
}


def print_grid(grid, rows, cols):
    for r in range(rows):
        base = r * cols
        print("  " + "".join(COLORS[grid[base + c]] for c in range(cols)))


def flood_fill_sim(grid, rows, cols, sr, sc, repl, snap_every=0):
    target = grid[sr * cols + sc]
    if target == repl:
        return 0
    steps = 0

    def dfs(r, c):
        nonlocal steps
        if r < 0 or r >= rows or c < 0 or c >= cols:
            return
        idx = r * cols + c
        if grid[idx] != target:
            return
        grid[idx] = repl
        steps += 1
        if snap_every > 0 and steps % snap_every == 0:
            print(f"\n  [Step {steps}]")
            print_grid(grid, rows, cols)
        dfs(r - 1, c)
        dfs(r + 1, c)
        dfs(r, c - 1)
        dfs(r, c + 1)

    dfs(sr, sc)
    return steps


def flood_fast(grid, rows, cols, r, c, target, repl, steps):
    if r < 0 or r >= rows or c < 0 or c >= cols:
        return steps
    idx = r * cols + c
    if grid[idx] != target:
        return steps
    grid[idx] = repl
    steps += 1
    steps = flood_fast(grid, rows, cols, r - 1, c, target, repl, steps)
    steps = flood_fast(grid, rows, cols, r + 1, c, target, repl, steps)
    steps = flood_fast(grid, rows, cols, r, c - 1, target, repl, steps)
    return flood_fast(grid, rows, cols, r, c + 1, target, repl, steps)


def run_demos():
    print("=== DEMO a) Binary Tree Traversals (N=7) ===")
    root = build_balanced(1, 7)
    pre, ino, post = [], [], []
    preorder_list(root, pre)
    inorder_list(root, ino)
    postorder_list(root, post)
    print("  Preorder:  " + " ".join(map(str, pre)))
    print("  Inorder:   " + " ".join(map(str, ino)))
    print("  Postorder: " + " ".join(map(str, post)))

    print("\n=== DEMO b) Cycle Detection ===")
    u_tree = [[1], [0, 2], [1]]
    u_tri = [[1, 2], [0, 2], [0, 1]]
    d_dag = [[1, 2], [3], [3], []]
    d_cyc = [[1], [], [3], [2]]
    d_self = [[0]]
    print(f"  Undirected tree (0-1-2):       {'YES' if has_cycle_undirected(u_tree) else 'NO'}")
    print(f"  Undirected triangle (0-1-2-0): {'YES' if has_cycle_undirected(u_tri) else 'NO'}")
    print(f"  Directed diamond DAG:          {'YES' if has_cycle_directed(d_dag) else 'NO'}")
    print(f"  Directed disconnected cycle:   {'YES' if has_cycle_directed(d_cyc) else 'NO'}")
    print(f"  Directed self-loop (0->0):     {'YES' if has_cycle_directed(d_self) else 'NO'}")

    print("\n=== DEMO c) Topological Sort (DAG) ===")
    dag = [[], [], [3], [1], [0, 1], [2, 0]]
    res = topo_sort(dag)
    print("  Order: " + " ".join(map(str, res)))
    not_dag = [[1], [2], [0]]
    print(f"  Cyclic graph check: {'OK' if topo_sort(not_dag) else 'Cycle detected (not a DAG)'}")

    print("\n=== DEMO d) All Simple Paths (0 -> 3) ===")
    p_demo = [[1, 2, 3], [2, 3], [1, 3], []]
    cnt = all_paths_dfs(p_demo, 0, 3, show=True)
    print(f"  Total paths: {cnt}")

    print("\n=== DEMO e) Flood Fill Color Simulation (8x8) ===")
    grid = [
        1,1,1,1,1,1,1,1,
        1,0,0,0,1,0,0,1,
        1,0,0,0,1,0,0,1,
        1,0,0,1,0,0,0,1,
        1,1,1,0,0,0,1,1,
        1,2,2,0,0,1,5,1,
        1,2,2,2,1,5,5,1,
        1,1,1,1,1,1,1,1,
    ]
    print(f"  Legend: {COLORS[0]} empty  {COLORS[1]} wall  {COLORS[2]} blue  "
          f"{COLORS[3]} green  {COLORS[4]} red  {COLORS[5]} yellow")
    print("\n  [Initial Grid]")
    print_grid(grid, 8, 8)

    f1 = flood_fill_sim(grid, 8, 8, 1, 1, 3)
    print(f"\n  [After Fill 1: (1,1) -> Green, {f1} cells]")
    print_grid(grid, 8, 8)

    print("\n  [Fill 2 Simulation: (3,4) -> Red, snapshot every 4 steps]")
    f2 = flood_fill_sim(grid, 8, 8, 3, 4, 4, snap_every=4)
    print(f"\n  [Final Grid: {f2} cells filled in Fill 2]")
    print_grid(grid, 8, 8)


def report(name, ms, acc):
    print(f"{name:<24} {ms:10.4f} ms  (checksum: {acc})")


def run_benchmarks():
    N_TREE, R_TREE = 32767, 200
    V, R_GRAPH = 2000, 200
    M, R_PATHS = 12, 20
    DIM, R_FLOOD = 32, 200

    print("\n=== BENCHMARKS (Python) ===")
    tree = build_balanced(1, N_TREE)

    acc = 0; t0 = now_ms()
    for _ in range(R_TREE):
        acc = sum_preorder(tree, acc)
    report("a) Preorder (200x)", now_ms() - t0, acc)

    acc = 0; t0 = now_ms()
    for _ in range(R_TREE):
        acc = sum_inorder(tree, acc)
    report("a) Inorder (200x)", now_ms() - t0, acc)

    acc = 0; t0 = now_ms()
    for _ in range(R_TREE):
        acc = sum_postorder(tree, acc)
    report("a) Postorder (200x)", now_ms() - t0, acc)

    u_bench = [[] for _ in range(V)]
    for i in range(1, V):
        p = (i - 1) // 2
        u_bench[p].append(i)
        u_bench[i].append(p)

    d_bench = [[] for _ in range(V)]
    for i in range(V):
        if 2 * i + 1 < V:
            d_bench[i].append(2 * i + 1)
        if 2 * i + 2 < V:
            d_bench[i].append(2 * i + 2)
        if 4 * i + 3 < V:
            d_bench[i].append(4 * i + 3)

    acc = 0; t0 = now_ms()
    for _ in range(R_GRAPH):
        acc += 1 if has_cycle_undirected(u_bench) else 0
    report("b) Undir cycle (200x)", now_ms() - t0, acc)

    acc = 0; t0 = now_ms()
    for _ in range(R_GRAPH):
        acc += 1 if has_cycle_directed(d_bench) else 0
    report("b) Dir cycle (200x)", now_ms() - t0, acc)

    acc = 0; t0 = now_ms()
    for _ in range(R_GRAPH):
        order = topo_sort(d_bench)
        if order is not None:
            acc += order[0] + order[-1]
    report("c) Topo sort (200x)", now_ms() - t0, acc)

    p_v = 3 * M + 1
    p_bench = [[] for _ in range(p_v)]
    for i in range(M):
        b, m = 3 * i, 3 * (i + 1)
        p_bench[b].extend((b + 1, b + 2))
        p_bench[b + 1].append(m)
        p_bench[b + 2].append(m)

    acc = 0; t0 = now_ms()
    for _ in range(R_PATHS):
        acc += all_paths_dfs(p_bench, 0, p_v - 1, False)
    report("d) All paths (20x)", now_ms() - t0, acc)

    grid = [0] * (DIM * DIM)
    acc = 0; t0 = now_ms()
    for i in range(R_FLOOD):
        repl = 2 if i % 2 == 0 else 0
        acc = flood_fast(grid, DIM, DIM, 0, 0, grid[0], repl, acc)
    report("e) Flood fill (200x)", now_ms() - t0, acc)


if __name__ == "__main__":
    run_demos()
    run_benchmarks()