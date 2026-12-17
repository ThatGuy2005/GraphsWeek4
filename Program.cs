using System;
using System.Collections.Generic;
using System.Diagnostics;
using System.Text;

class Program
{
    /* ---------- a) Binary Tree Traversals ---------- */
    class Node
    {
        public int Val;
        public Node Left;
        public Node Right;
        public Node(int val) { Val = val; }
    }

    static long _acc;
    static int _topoPos;
    static long _pathCount;
    static int _fillSteps;

    static Node BuildBalanced(int lo, int hi)
    {
        if (lo > hi) return null;
        int mid = lo + (hi - lo) / 2;
        return new Node(mid)
        {
            Left = BuildBalanced(lo, mid - 1),
            Right = BuildBalanced(mid + 1, hi)
        };
    }

    static void PrintPreorder(Node n)
    {
        if (n == null) return;
        Console.Write($"{n.Val} ");
        PrintPreorder(n.Left);
        PrintPreorder(n.Right);
    }

    static void PrintInorder(Node n)
    {
        if (n == null) return;
        PrintInorder(n.Left);
        Console.Write($"{n.Val} ");
        PrintInorder(n.Right);
    }

    static void PrintPostorder(Node n)
    {
        if (n == null) return;
        PrintPostorder(n.Left);
        PrintPostorder(n.Right);
        Console.Write($"{n.Val} ");
    }

    static void SumPreorder(Node n)
    {
        if (n == null) return;
        _acc += n.Val;
        SumPreorder(n.Left);
        SumPreorder(n.Right);
    }

    static void SumInorder(Node n)
    {
        if (n == null) return;
        SumInorder(n.Left);
        _acc += n.Val;
        SumInorder(n.Right);
    }

    static void SumPostorder(Node n)
    {
        if (n == null) return;
        SumPostorder(n.Left);
        SumPostorder(n.Right);
        _acc += n.Val;
    }

    /* ---------- Graph Helpers ---------- */
    static List<int>[] MakeGraph(int n)
    {
        var adj = new List<int>[n];
        for (int i = 0; i < n; i++) adj[i] = new List<int>();
        return adj;
    }

    static void AddUndirected(List<int>[] adj, int u, int v)
    {
        adj[u].Add(v);
        adj[v].Add(u);
    }

    /* ---------- b) Cycle Detection ---------- */
    static bool DfsUndir(List<int>[] adj, int u, int parent, bool[] vis)
    {
        vis[u] = true;
        var nbrs = adj[u];
        for (int i = 0; i < nbrs.Count; i++)
        {
            int v = nbrs[i];
            if (!vis[v])
            {
                if (DfsUndir(adj, v, u, vis)) return true;
            }
            else if (v != parent)
            {
                return true;
            }
        }
        return false;
    }

    static bool HasCycleUndirected(List<int>[] adj, bool[] vis)
    {
        Array.Clear(vis, 0, vis.Length);
        for (int i = 0; i < adj.Length; i++)
        {
            if (!vis[i] && DfsUndir(adj, i, -1, vis)) return true;
        }
        return false;
    }

    static bool DfsDir(List<int>[] adj, int u, byte[] state)
    {
        state[u] = 1;
        var nbrs = adj[u];
        for (int i = 0; i < nbrs.Count; i++)
        {
            int v = nbrs[i];
            if (state[v] == 1) return true;
            if (state[v] == 0 && DfsDir(adj, v, state)) return true;
        }
        state[u] = 2;
        return false;
    }

    static bool HasCycleDirected(List<int>[] adj, byte[] state)
    {
        Array.Clear(state, 0, state.Length);
        for (int i = 0; i < adj.Length; i++)
        {
            if (state[i] == 0 && DfsDir(adj, i, state)) return true;
        }
        return false;
    }

    /* ---------- c) Topological Sort (DFS) ---------- */
    static bool DfsTopo(List<int>[] adj, int u, byte[] state, int[] order)
    {
        state[u] = 1;
        var nbrs = adj[u];
        for (int i = 0; i < nbrs.Count; i++)
        {
            int v = nbrs[i];
            if (state[v] == 1) return false;
            if (state[v] == 0 && !DfsTopo(adj, v, state, order)) return false;
        }
        state[u] = 2;
        order[--_topoPos] = u;
        return true;
    }

    static bool TopoSort(List<int>[] adj, byte[] state, int[] order)
    {
        Array.Clear(state, 0, state.Length);
        _topoPos = adj.Length;
        for (int i = 0; i < adj.Length; i++)
        {
            if (state[i] == 0 && !DfsTopo(adj, i, state, order)) return false;
        }
        return true;
    }

    /* ---------- d) All Simple Paths Between Two Nodes ---------- */
    static void AllPathsDfs(List<int>[] adj, int u, int target,
                            bool[] onPath, int[] path, int depth, bool show)
    {
        onPath[u] = true;
        path[depth] = u;
        if (u == target)
        {
            _pathCount++;
            if (show)
            {
                var sb = new StringBuilder("  ");
                for (int i = 0; i <= depth; i++)
                {
                    sb.Append(path[i]);
                    if (i < depth) sb.Append(" -> ");
                }
                Console.WriteLine(sb.ToString());
            }
        }
        else
        {
            var nbrs = adj[u];
            for (int i = 0; i < nbrs.Count; i++)
            {
                int v = nbrs[i];
                if (!onPath[v]) AllPathsDfs(adj, v, target, onPath, path, depth + 1, show);
            }
        }
        onPath[u] = false;
    }

    /* ---------- e) Flood Fill (DFS + Color Simulation) ---------- */
    static readonly int[] DR = { -1, 1, 0, 0 };
    static readonly int[] DC = { 0, 0, -1, 1 };
    static readonly string[] Colors = {
        "\x1b[40m..\x1b[0m",
        "\x1b[47m\x1b[30m##\x1b[0m",
        "\x1b[44m\x1b[97mBB\x1b[0m",
        "\x1b[42m\x1b[30mGG\x1b[0m",
        "\x1b[41m\x1b[97mRR\x1b[0m",
        "\x1b[43m\x1b[30mYY\x1b[0m"
    };

    static void PrintGrid(int[] grid, int rows, int cols)
    {
        var sb = new StringBuilder();
        for (int r = 0; r < rows; r++)
        {
            sb.Append("  ");
            int baseIdx = r * cols;
            for (int c = 0; c < cols; c++) sb.Append(Colors[grid[baseIdx + c]]);
            sb.Append('\n');
        }
        Console.Write(sb.ToString());
    }

    static void FloodSimDfs(int[] grid, int rows, int cols,
                            int r, int c, int target, int repl, int snapEvery)
    {
        if (r < 0 || r >= rows || c < 0 || c >= cols) return;
        int idx = r * cols + c;
        if (grid[idx] != target) return;
        grid[idx] = repl;
        _fillSteps++;
        if (snapEvery > 0 && _fillSteps % snapEvery == 0)
        {
            Console.WriteLine($"\n  [Step {_fillSteps}]");
            PrintGrid(grid, rows, cols);
        }
        for (int k = 0; k < 4; k++)
        {
            FloodSimDfs(grid, rows, cols, r + DR[k], c + DC[k], target, repl, snapEvery);
        }
    }

    static int FloodFillSim(int[] grid, int rows, int cols, int sr, int sc, int repl, int snapEvery)
    {
        int target = grid[sr * cols + sc];
        if (target == repl) return 0;
        _fillSteps = 0;
        FloodSimDfs(grid, rows, cols, sr, sc, target, repl, snapEvery);
        return _fillSteps;
    }

    static void FloodFast(int[] grid, int rows, int cols, int r, int c, int target, int repl)
    {
        if (r < 0 || r >= rows || c < 0 || c >= cols) return;
        int idx = r * cols + c;
        if (grid[idx] != target) return;
        grid[idx] = repl;
        _acc++;
        FloodFast(grid, rows, cols, r - 1, c, target, repl);
        FloodFast(grid, rows, cols, r + 1, c, target, repl);
        FloodFast(grid, rows, cols, r, c - 1, target, repl);
        FloodFast(grid, rows, cols, r, c + 1, target, repl);
    }

    static void RunDemos()
    {
        Console.WriteLine("=== DEMO a) Binary Tree Traversals (N=7) ===");
        Node root = BuildBalanced(1, 7);
        Console.Write("  Preorder:  "); PrintPreorder(root); Console.WriteLine();
        Console.Write("  Inorder:   "); PrintInorder(root); Console.WriteLine();
        Console.Write("  Postorder: "); PrintPostorder(root); Console.WriteLine();

        Console.WriteLine("\n=== DEMO b) Cycle Detection ===");
        var vis = new bool[10];
        var state = new byte[10];

        var uTree = MakeGraph(3);
        AddUndirected(uTree, 0, 1); AddUndirected(uTree, 1, 2);
        Console.WriteLine($"  Undirected tree (0-1-2):       {(HasCycleUndirected(uTree, vis) ? "YES" : "NO")}");

        var uTri = MakeGraph(3);
        AddUndirected(uTri, 0, 1); AddUndirected(uTri, 1, 2); AddUndirected(uTri, 2, 0);
        Console.WriteLine($"  Undirected triangle (0-1-2-0): {(HasCycleUndirected(uTri, vis) ? "YES" : "NO")}");

        var dDag = MakeGraph(4);
        dDag[0].Add(1); dDag[0].Add(2); dDag[1].Add(3); dDag[2].Add(3);
        Console.WriteLine($"  Directed diamond DAG:          {(HasCycleDirected(dDag, state) ? "YES" : "NO")}");

        var dCyc = MakeGraph(4);
        dCyc[0].Add(1); dCyc[2].Add(3); dCyc[3].Add(2);
        Console.WriteLine($"  Directed disconnected cycle:   {(HasCycleDirected(dCyc, state) ? "YES" : "NO")}");

        var dSelf = MakeGraph(1);
        dSelf[0].Add(0);
        Console.WriteLine($"  Directed self-loop (0->0):     {(HasCycleDirected(dSelf, state) ? "YES" : "NO")}");

        Console.WriteLine("\n=== DEMO c) Topological Sort (DAG) ===");
        var dag = MakeGraph(6);
        dag[5].Add(2); dag[5].Add(0);
        dag[4].Add(0); dag[4].Add(1);
        dag[2].Add(3); dag[3].Add(1);
        var order = new int[6];
        if (TopoSort(dag, state, order))
        {
            Console.WriteLine("  Order: " + string.Join(" ", order));
        }
        var notDag = MakeGraph(3);
        notDag[0].Add(1); notDag[1].Add(2); notDag[2].Add(0);
        Console.WriteLine($"  Cyclic graph check: {(TopoSort(notDag, state, order) ? "OK" : "Cycle detected (not a DAG)")}");

        Console.WriteLine("\n=== DEMO d) All Simple Paths (0 -> 3) ===");
        var pDemo = MakeGraph(4);
        pDemo[0].Add(1); pDemo[0].Add(2); pDemo[0].Add(3);
        pDemo[1].Add(2); pDemo[2].Add(1);
        pDemo[1].Add(3); pDemo[2].Add(3);
        _pathCount = 0;
        AllPathsDfs(pDemo, 0, 3, new bool[4], new int[4], 0, true);
        Console.WriteLine($"  Total paths: {_pathCount}");

        Console.WriteLine("\n=== DEMO e) Flood Fill Color Simulation (8x8) ===");
        int[] grid = {
            1,1,1,1,1,1,1,1,
            1,0,0,0,1,0,0,1,
            1,0,0,0,1,0,0,1,
            1,0,0,1,0,0,0,1,
            1,1,1,0,0,0,1,1,
            1,2,2,0,0,1,5,1,
            1,2,2,2,1,5,5,1,
            1,1,1,1,1,1,1,1
        };
        Console.WriteLine($"  Legend: {Colors[0]} empty  {Colors[1]} wall  {Colors[2]} blue  " +
                          $"{Colors[3]} green  {Colors[4]} red  {Colors[5]} yellow");
        Console.WriteLine("\n  [Initial Grid]");
        PrintGrid(grid, 8, 8);

        int f1 = FloodFillSim(grid, 8, 8, 1, 1, 3, 0);
        Console.WriteLine($"\n  [After Fill 1: (1,1) -> Green, {f1} cells]");
        PrintGrid(grid, 8, 8);

        Console.WriteLine("\n  [Fill 2 Simulation: (3,4) -> Red, snapshot every 4 steps]");
        int f2 = FloodFillSim(grid, 8, 8, 3, 4, 4, 4);
        Console.WriteLine($"\n  [Final Grid: {f2} cells filled in Fill 2]");
        PrintGrid(grid, 8, 8);
    }

    static void Report(string name, Stopwatch sw, long checksum)
    {
        Console.WriteLine($"{name,-24} {sw.Elapsed.TotalMilliseconds,10:F4} ms  (checksum: {checksum})");
    }

    static void RunBenchmarks()
    {
        const int NTree = 32767, RTree = 200;
        const int V = 2000, RGraph = 200;
        const int M = 12, RPaths = 20;
        const int Dim = 32, RFlood = 200;

        Console.WriteLine("\n=== BENCHMARKS (C#, post-warmup) ===");
        Node tree = BuildBalanced(1, NTree);

        for (int i = 0; i < 20; i++) { SumPreorder(tree); SumInorder(tree); SumPostorder(tree); }

        _acc = 0; var sw = Stopwatch.StartNew();
        for (int i = 0; i < RTree; i++) SumPreorder(tree);
        sw.Stop(); Report("a) Preorder (200x)", sw, _acc);

        _acc = 0; sw = Stopwatch.StartNew();
        for (int i = 0; i < RTree; i++) SumInorder(tree);
        sw.Stop(); Report("a) Inorder (200x)", sw, _acc);

        _acc = 0; sw = Stopwatch.StartNew();
        for (int i = 0; i < RTree; i++) SumPostorder(tree);
        sw.Stop(); Report("a) Postorder (200x)", sw, _acc);

        var uBench = MakeGraph(V);
        for (int i = 1; i < V; i++) AddUndirected(uBench, (i - 1) / 2, i);

        var dBench = MakeGraph(V);
        for (int i = 0; i < V; i++)
        {
            if (2 * i + 1 < V) dBench[i].Add(2 * i + 1);
            if (2 * i + 2 < V) dBench[i].Add(2 * i + 2);
            if (4 * i + 3 < V) dBench[i].Add(4 * i + 3);
        }

        var vis = new bool[V];
        var state = new byte[V];
        var order = new int[V];

        for (int i = 0; i < 20; i++)
        {
            HasCycleUndirected(uBench, vis);
            HasCycleDirected(dBench, state);
            TopoSort(dBench, state, order);
        }

        _acc = 0; sw = Stopwatch.StartNew();
        for (int i = 0; i < RGraph; i++) if (HasCycleUndirected(uBench, vis)) _acc++;
        sw.Stop(); Report("b) Undir cycle (200x)", sw, _acc);

        _acc = 0; sw = Stopwatch.StartNew();
        for (int i = 0; i < RGraph; i++) if (HasCycleDirected(dBench, state)) _acc++;
        sw.Stop(); Report("b) Dir cycle (200x)", sw, _acc);

        _acc = 0; sw = Stopwatch.StartNew();
        for (int i = 0; i < RGraph; i++)
        {
            if (TopoSort(dBench, state, order)) _acc += order[0] + order[V - 1];
        }
        sw.Stop(); Report("c) Topo sort (200x)", sw, _acc);

        int pV = 3 * M + 1;
        var pBench = MakeGraph(pV);
        for (int i = 0; i < M; i++)
        {
            int b = 3 * i, m = 3 * (i + 1);
            pBench[b].Add(b + 1); pBench[b].Add(b + 2);
            pBench[b + 1].Add(m); pBench[b + 2].Add(m);
        }
        var onPath = new bool[pV];
        var path = new int[pV];
        for (int i = 0; i < 5; i++) AllPathsDfs(pBench, 0, pV - 1, onPath, path, 0, false);

        _pathCount = 0; sw = Stopwatch.StartNew();
        for (int i = 0; i < RPaths; i++) AllPathsDfs(pBench, 0, pV - 1, onPath, path, 0, false);
        sw.Stop(); Report("d) All paths (20x)", sw, _pathCount);

        var grid = new int[Dim * Dim];
        for (int i = 0; i < 20; i++) FloodFast(grid, Dim, Dim, 0, 0, grid[0], (i % 2 == 0) ? 2 : 0);

        _acc = 0; sw = Stopwatch.StartNew();
        for (int i = 0; i < RFlood; i++) FloodFast(grid, Dim, Dim, 0, 0, grid[0], (i % 2 == 0) ? 2 : 0);
        sw.Stop(); Report("e) Flood fill (200x)", sw, _acc);
    }

    static void Main()
    {
        RunDemos();
        RunBenchmarks();
    }
}