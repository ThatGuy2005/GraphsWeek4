package org.example;

import java.util.*;

public class Main {
    /* ---------- a) Binary Tree Traversals ---------- */
    static class Node {
        int val;
        Node left, right;
        Node(int val) { this.val = val; }
    }

    static long acc;
    static int topoPos;
    static long pathCount;
    static int fillSteps;

    static Node buildBalanced(int lo, int hi) {
        if (lo > hi) return null;
        int mid = lo + (hi - lo) / 2;
        Node n = new Node(mid);
        n.left = buildBalanced(lo, mid - 1);
        n.right = buildBalanced(mid + 1, hi);
        return n;
    }

    static void printPreorder(Node n) {
        if (n == null) return;
        System.out.print(n.val + " ");
        printPreorder(n.left);
        printPreorder(n.right);
    }

    static void printInorder(Node n) {
        if (n == null) return;
        printInorder(n.left);
        System.out.print(n.val + " ");
        printInorder(n.right);
    }

    static void printPostorder(Node n) {
        if (n == null) return;
        printPostorder(n.left);
        printPostorder(n.right);
        System.out.print(n.val + " ");
    }

    static void sumPreorder(Node n) {
        if (n == null) return;
        acc += n.val;
        sumPreorder(n.left);
        sumPreorder(n.right);
    }

    static void sumInorder(Node n) {
        if (n == null) return;
        sumInorder(n.left);
        acc += n.val;
        sumInorder(n.right);
    }

    static void sumPostorder(Node n) {
        if (n == null) return;
        sumPostorder(n.left);
        sumPostorder(n.right);
        acc += n.val;
    }

    /* ---------- Graph Helpers ---------- */
    static List<List<Integer>> makeGraph(int n) {
        List<List<Integer>> adj = new ArrayList<>(n);
        for (int i = 0; i < n; i++) adj.add(new ArrayList<>());
        return adj;
    }

    static void addUndirected(List<List<Integer>> adj, int u, int v) {
        adj.get(u).add(v);
        adj.get(v).add(u);
    }

    /* ---------- b) Cycle Detection ---------- */
    static boolean dfsUndir(List<List<Integer>> adj, int u, int parent, boolean[] vis) {
        vis[u] = true;
        List<Integer> nbrs = adj.get(u);
        for (int i = 0; i < nbrs.size(); i++) {
            int v = nbrs.get(i);
            if (!vis[v]) {
                if (dfsUndir(adj, v, u, vis)) return true;
            } else if (v != parent) {
                return true;
            }
        }
        return false;
    }

    static boolean hasCycleUndirected(List<List<Integer>> adj, boolean[] vis) {
        Arrays.fill(vis, false);
        for (int i = 0; i < adj.size(); i++) {
            if (!vis[i] && dfsUndir(adj, i, -1, vis)) return true;
        }
        return false;
    }

    static boolean dfsDir(List<List<Integer>> adj, int u, byte[] state) {
        state[u] = 1;
        List<Integer> nbrs = adj.get(u);
        for (int i = 0; i < nbrs.size(); i++) {
            int v = nbrs.get(i);
            if (state[v] == 1) return true;
            if (state[v] == 0 && dfsDir(adj, v, state)) return true;
        }
        state[u] = 2;
        return false;
    }

    static boolean hasCycleDirected(List<List<Integer>> adj, byte[] state) {
        Arrays.fill(state, (byte) 0);
        for (int i = 0; i < adj.size(); i++) {
            if (state[i] == 0 && dfsDir(adj, i, state)) return true;
        }
        return false;
    }

    /* ---------- c) Topological Sort (DFS) ---------- */
    static boolean dfsTopo(List<List<Integer>> adj, int u, byte[] state, int[] order) {
        state[u] = 1;
        List<Integer> nbrs = adj.get(u);
        for (int i = 0; i < nbrs.size(); i++) {
            int v = nbrs.get(i);
            if (state[v] == 1) return false;
            if (state[v] == 0 && !dfsTopo(adj, v, state, order)) return false;
        }
        state[u] = 2;
        order[--topoPos] = u;
        return true;
    }

    static boolean topoSort(List<List<Integer>> adj, byte[] state, int[] order) {
        Arrays.fill(state, (byte) 0);
        topoPos = adj.size();
        for (int i = 0; i < adj.size(); i++) {
            if (state[i] == 0 && !dfsTopo(adj, i, state, order)) return false;
        }
        return true;
    }

    /* ---------- d) All Simple Paths Between Two Nodes ---------- */
    static void allPathsDfs(List<List<Integer>> adj, int u, int target,
                            boolean[] onPath, int[] path, int depth, boolean show) {
        onPath[u] = true;
        path[depth] = u;
        if (u == target) {
            pathCount++;
            if (show) {
                StringBuilder sb = new StringBuilder("  ");
                for (int i = 0; i <= depth; i++) {
                    sb.append(path[i]);
                    if (i < depth) sb.append(" -> ");
                }
                System.out.println(sb.toString());
            }
        } else {
            List<Integer> nbrs = adj.get(u);
            for (int i = 0; i < nbrs.size(); i++) {
                int v = nbrs.get(i);
                if (!onPath[v]) allPathsDfs(adj, v, target, onPath, path, depth + 1, show);
            }
        }
        onPath[u] = false;
    }

    /* ---------- e) Flood Fill (DFS + Color Simulation) ---------- */
    static final int[] DR = {-1, 1, 0, 0};
    static final int[] DC = {0, 0, -1, 1};
    static final String[] COLORS = {
            "\033[40m..\033[0m",
            "\033[47m\033[30m##\033[0m",
            "\033[44m\033[97mBB\033[0m",
            "\033[42m\033[30mGG\033[0m",
            "\033[41m\033[97mRR\033[0m",
            "\033[43m\033[30mYY\033[0m"
    };

    static void printGrid(int[] grid, int rows, int cols) {
        StringBuilder sb = new StringBuilder();
        for (int r = 0; r < rows; r++) {
            sb.append("  ");
            int base = r * cols;
            for (int c = 0; c < cols; c++) sb.append(COLORS[grid[base + c]]);
            sb.append('\n');
        }
        System.out.print(sb.toString());
    }

    static void floodSimDfs(int[] grid, int rows, int cols,
                            int r, int c, int target, int repl, int snapEvery) {
        if (r < 0 || r >= rows || c < 0 || c >= cols) return;
        int idx = r * cols + c;
        if (grid[idx] != target) return;
        grid[idx] = repl;
        fillSteps++;
        if (snapEvery > 0 && fillSteps % snapEvery == 0) {
            System.out.printf("%n  [Step %d]%n", fillSteps);
            printGrid(grid, rows, cols);
        }
        for (int k = 0; k < 4; k++) {
            floodSimDfs(grid, rows, cols, r + DR[k], c + DC[k], target, repl, snapEvery);
        }
    }

    static int floodFillSim(int[] grid, int rows, int cols, int sr, int sc, int repl, int snapEvery) {
        int target = grid[sr * cols + sc];
        if (target == repl) return 0;
        fillSteps = 0;
        floodSimDfs(grid, rows, cols, sr, sc, target, repl, snapEvery);
        return fillSteps;
    }

    static void floodFast(int[] grid, int rows, int cols, int r, int c, int target, int repl) {
        if (r < 0 || r >= rows || c < 0 || c >= cols) return;
        int idx = r * cols + c;
        if (grid[idx] != target) return;
        grid[idx] = repl;
        acc++;
        floodFast(grid, rows, cols, r - 1, c, target, repl);
        floodFast(grid, rows, cols, r + 1, c, target, repl);
        floodFast(grid, rows, cols, r, c - 1, target, repl);
        floodFast(grid, rows, cols, r, c + 1, target, repl);
    }

    static void runDemos() {
        System.out.println("=== DEMO a) Binary Tree Traversals (N=7) ===");
        Node root = buildBalanced(1, 7);
        System.out.print("  Preorder:  "); printPreorder(root);  System.out.println();
        System.out.print("  Inorder:   "); printInorder(root);   System.out.println();
        System.out.print("  Postorder: "); printPostorder(root); System.out.println();

        System.out.println("\n=== DEMO b) Cycle Detection ===");
        boolean[] vis = new boolean[10];
        byte[] state = new byte[10];

        List<List<Integer>> uTree = makeGraph(3);
        addUndirected(uTree, 0, 1); addUndirected(uTree, 1, 2);
        System.out.println("  Undirected tree (0-1-2):       " + (hasCycleUndirected(uTree, vis) ? "YES" : "NO"));

        List<List<Integer>> uTri = makeGraph(3);
        addUndirected(uTri, 0, 1); addUndirected(uTri, 1, 2); addUndirected(uTri, 2, 0);
        System.out.println("  Undirected triangle (0-1-2-0): " + (hasCycleUndirected(uTri, vis) ? "YES" : "NO"));

        List<List<Integer>> dDag = makeGraph(4);
        dDag.get(0).add(1); dDag.get(0).add(2); dDag.get(1).add(3); dDag.get(2).add(3);
        System.out.println("  Directed diamond DAG:          " + (hasCycleDirected(dDag, state) ? "YES" : "NO"));

        List<List<Integer>> dCyc = makeGraph(4);
        dCyc.get(0).add(1); dCyc.get(2).add(3); dCyc.get(3).add(2);
        System.out.println("  Directed disconnected cycle:   " + (hasCycleDirected(dCyc, state) ? "YES" : "NO"));

        List<List<Integer>> dSelf = makeGraph(1);
        dSelf.get(0).add(0);
        System.out.println("  Directed self-loop (0->0):     " + (hasCycleDirected(dSelf, state) ? "YES" : "NO"));

        System.out.println("\n=== DEMO c) Topological Sort (DAG) ===");
        List<List<Integer>> dag = makeGraph(6);
        dag.get(5).add(2); dag.get(5).add(0);
        dag.get(4).add(0); dag.get(4).add(1);
        dag.get(2).add(3); dag.get(3).add(1);
        int[] order = new int[6];
        if (topoSort(dag, state, order)) {
            System.out.print("  Order: ");
            for (int v : order) System.out.print(v + " ");
            System.out.println();
        }
        List<List<Integer>> notDag = makeGraph(3);
        notDag.get(0).add(1); notDag.get(1).add(2); notDag.get(2).add(0);
        System.out.println("  Cyclic graph check: " + (topoSort(notDag, state, order) ? "OK" : "Cycle detected (not a DAG)"));

        System.out.println("\n=== DEMO d) All Simple Paths (0 -> 3) ===");
        List<List<Integer>> pDemo = makeGraph(4);
        pDemo.get(0).add(1); pDemo.get(0).add(2); pDemo.get(0).add(3);
        pDemo.get(1).add(2); pDemo.get(2).add(1);
        pDemo.get(1).add(3); pDemo.get(2).add(3);
        pathCount = 0;
        allPathsDfs(pDemo, 0, 3, new boolean[4], new int[4], 0, true);
        System.out.println("  Total paths: " + pathCount);

        System.out.println("\n=== DEMO e) Flood Fill Color Simulation (8x8) ===");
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
        System.out.printf("  Legend: %s empty  %s wall  %s blue  %s green  %s red  %s yellow%n",
                COLORS[0], COLORS[1], COLORS[2], COLORS[3], COLORS[4], COLORS[5]);
        System.out.println("\n  [Initial Grid]");
        printGrid(grid, 8, 8);

        int f1 = floodFillSim(grid, 8, 8, 1, 1, 3, 0);
        System.out.printf("%n  [After Fill 1: (1,1) -> Green, %d cells]%n", f1);
        printGrid(grid, 8, 8);

        System.out.println("\n  [Fill 2 Simulation: (3,4) -> Red, snapshot every 4 steps]");
        int f2 = floodFillSim(grid, 8, 8, 3, 4, 4, 4);
        System.out.printf("%n  [Final Grid: %d cells filled in Fill 2]%n", f2);
        printGrid(grid, 8, 8);
    }

    static void report(String name, long startNs, long checksum) {
        double ms = (System.nanoTime() - startNs) / 1_000_000.0;
        System.out.printf("%-24s %10.4f ms  (checksum: %d)%n", name, ms, checksum);
    }

    static void runBenchmarks() {
        final int N_TREE = 32767, R_TREE = 200;
        final int V = 2000, R_GRAPH = 200;
        final int M = 12, R_PATHS = 20;
        final int DIM = 32, R_FLOOD = 200;

        System.out.println("\n=== BENCHMARKS (Java, post-warmup) ===");
        Node tree = buildBalanced(1, N_TREE);

        // Warm-up traversals
        for (int i = 0; i < 20; i++) { sumPreorder(tree); sumInorder(tree); sumPostorder(tree); }

        acc = 0; long t0 = System.nanoTime();
        for (int i = 0; i < R_TREE; i++) sumPreorder(tree);
        report("a) Preorder (200x)", t0, acc);

        acc = 0; t0 = System.nanoTime();
        for (int i = 0; i < R_TREE; i++) sumInorder(tree);
        report("a) Inorder (200x)", t0, acc);

        acc = 0; t0 = System.nanoTime();
        for (int i = 0; i < R_TREE; i++) sumPostorder(tree);
        report("a) Postorder (200x)", t0, acc);

        List<List<Integer>> uBench = makeGraph(V);
        for (int i = 1; i < V; i++) addUndirected(uBench, (i - 1) / 2, i);

        List<List<Integer>> dBench = makeGraph(V);
        for (int i = 0; i < V; i++) {
            if (2 * i + 1 < V) dBench.get(i).add(2 * i + 1);
            if (2 * i + 2 < V) dBench.get(i).add(2 * i + 2);
            if (4 * i + 3 < V) dBench.get(i).add(4 * i + 3);
        }

        boolean[] vis = new boolean[V];
        byte[] state = new byte[V];
        int[] order = new int[V];

        // Warm-up graph routines
        for (int i = 0; i < 20; i++) {
            hasCycleUndirected(uBench, vis);
            hasCycleDirected(dBench, state);
            topoSort(dBench, state, order);
        }

        acc = 0; t0 = System.nanoTime();
        for (int i = 0; i < R_GRAPH; i++) if (hasCycleUndirected(uBench, vis)) acc++;
        report("b) Undir cycle (200x)", t0, acc);

        acc = 0; t0 = System.nanoTime();
        for (int i = 0; i < R_GRAPH; i++) if (hasCycleDirected(dBench, state)) acc++;
        report("b) Dir cycle (200x)", t0, acc);

        acc = 0; t0 = System.nanoTime();
        for (int i = 0; i < R_GRAPH; i++) {
            if (topoSort(dBench, state, order)) acc += order[0] + order[V - 1];
        }
        report("c) Topo sort (200x)", t0, acc);

        int pV = 3 * M + 1;
        List<List<Integer>> pBench = makeGraph(pV);
        for (int i = 0; i < M; i++) {
            int b = 3 * i, m = 3 * (i + 1);
            pBench.get(b).add(b + 1); pBench.get(b).add(b + 2);
            pBench.get(b + 1).add(m); pBench.get(b + 2).add(m);
        }
        boolean[] onPath = new boolean[pV];
        int[] path = new int[pV];
        for (int i = 0; i < 5; i++) allPathsDfs(pBench, 0, pV - 1, onPath, path, 0, false);

        pathCount = 0; t0 = System.nanoTime();
        for (int i = 0; i < R_PATHS; i++) allPathsDfs(pBench, 0, pV - 1, onPath, path, 0, false);
        report("d) All paths (20x)", t0, pathCount);

        int[] grid = new int[DIM * DIM];
        for (int i = 0; i < 20; i++) floodFast(grid, DIM, DIM, 0, 0, grid[0], (i % 2 == 0) ? 2 : 0);

        acc = 0; t0 = System.nanoTime();
        for (int i = 0; i < R_FLOOD; i++) floodFast(grid, DIM, DIM, 0, 0, grid[0], (i % 2 == 0) ? 2 : 0);
        report("e) Flood fill (200x)", t0, acc);
    }

    public static void main(String[] args) {
        runDemos();
        runBenchmarks();
    }
}