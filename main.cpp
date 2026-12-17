#define _POSIX_C_SOURCE 199309L
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <string.h>
#include <stdint.h>

#ifdef _WIN32
#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#else
#include <time.h>
#endif

/* ---------- Timer ---------- */
static double now_ms(void) {
#ifdef _WIN32
    static LARGE_INTEGER freq;
    LARGE_INTEGER cnt;
    if (freq.QuadPart == 0) QueryPerformanceFrequency(&freq);
    QueryPerformanceCounter(&cnt);
    return (double)cnt.QuadPart * 1000.0 / (double)freq.QuadPart;
#else
    struct timespec ts;
    clock_gettime(CLOCK_MONOTONIC, &ts);
    return (double)ts.tv_sec * 1000.0 + (double)ts.tv_nsec / 1e6;
#endif
}

/* ---------- Adjacency List Graph ---------- */
typedef struct {
    int n, ec;
    int *head, *to, *nxt;
} Graph;

static Graph graph_create(int n, int max_edges) {
    Graph g;
    g.n = n;
    g.ec = 0;
    g.head = (int *)malloc((size_t)n * sizeof(int));
    g.to   = (int *)malloc((size_t)max_edges * sizeof(int));
    g.nxt  = (int *)malloc((size_t)max_edges * sizeof(int));
    for (int i = 0; i < n; i++) g.head[i] = -1;
    return g;
}

static void graph_add_edge(Graph *g, int u, int v) {
    g->to[g->ec] = v;
    g->nxt[g->ec] = g->head[u];
    g->head[u] = g->ec++;
}

static void graph_add_undirected(Graph *g, int u, int v) {
    graph_add_edge(g, u, v);
    graph_add_edge(g, v, u);
}

static void graph_free(Graph *g) {
    free(g->head);
    free(g->to);
    free(g->nxt);
}

/* ---------- a) Binary Tree Traversals ---------- */
typedef struct Node {
    int val;
    struct Node *left, *right;
} Node;

static Node *build_balanced(int lo, int hi) {
    if (lo > hi) return NULL;
    int mid = lo + (hi - lo) / 2;
    Node *node = (Node *)malloc(sizeof(Node));
    node->val = mid;
    node->left = build_balanced(lo, mid - 1);
    node->right = build_balanced(mid + 1, hi);
    return node;
}

static void free_tree(Node *n) {
    if (!n) return;
    free_tree(n->left);
    free_tree(n->right);
    free(n);
}

static void print_preorder(const Node *n) {
    if (!n) return;
    printf("%d ", n->val);
    print_preorder(n->left);
    print_preorder(n->right);
}

static void print_inorder(const Node *n) {
    if (!n) return;
    print_inorder(n->left);
    printf("%d ", n->val);
    print_inorder(n->right);
}

static void print_postorder(const Node *n) {
    if (!n) return;
    print_postorder(n->left);
    print_postorder(n->right);
    printf("%d ", n->val);
}

static void sum_preorder(const Node *n, long long *acc) {
    if (!n) return;
    *acc += n->val;
    sum_preorder(n->left, acc);
    sum_preorder(n->right, acc);
}

static void sum_inorder(const Node *n, long long *acc) {
    if (!n) return;
    sum_inorder(n->left, acc);
    *acc += n->val;
    sum_inorder(n->right, acc);
}

static void sum_postorder(const Node *n, long long *acc) {
    if (!n) return;
    sum_postorder(n->left, acc);
    sum_postorder(n->right, acc);
    *acc += n->val;
}

/* ---------- b) Cycle Detection ---------- */
static bool dfs_undir_cycle(const Graph *g, int u, int parent, bool *vis) {
    vis[u] = true;
    for (int e = g->head[u]; e != -1; e = g->nxt[e]) {
        int v = g->to[e];
        if (!vis[v]) {
            if (dfs_undir_cycle(g, v, u, vis)) return true;
        } else if (v != parent) {
            return true;
        }
    }
    return false;
}

static bool has_cycle_undirected(const Graph *g, bool *vis) {
    memset(vis, 0, (size_t)g->n * sizeof(bool));
    for (int i = 0; i < g->n; i++) {
        if (!vis[i] && dfs_undir_cycle(g, i, -1, vis)) return true;
    }
    return false;
}

static bool dfs_dir_cycle(const Graph *g, int u, unsigned char *state) {
    state[u] = 1;
    for (int e = g->head[u]; e != -1; e = g->nxt[e]) {
        int v = g->to[e];
        if (state[v] == 1) return true;
        if (state[v] == 0 && dfs_dir_cycle(g, v, state)) return true;
    }
    state[u] = 2;
    return false;
}

static bool has_cycle_directed(const Graph *g, unsigned char *state) {
    memset(state, 0, (size_t)g->n);
    for (int i = 0; i < g->n; i++) {
        if (state[i] == 0 && dfs_dir_cycle(g, i, state)) return true;
    }
    return false;
}

/* ---------- c) Topological Sort (DFS) ---------- */
static bool dfs_topo(const Graph *g, int u, unsigned char *state, int *order, int *pos) {
    state[u] = 1;
    for (int e = g->head[u]; e != -1; e = g->nxt[e]) {
        int v = g->to[e];
        if (state[v] == 1) return false; /* Cycle found -> not a DAG */
        if (state[v] == 0 && !dfs_topo(g, v, state, order, pos)) return false;
    }
    state[u] = 2;
    order[--(*pos)] = u;
    return true;
}

static bool topo_sort(const Graph *g, unsigned char *state, int *order) {
    memset(state, 0, (size_t)g->n);
    int pos = g->n;
    for (int i = 0; i < g->n; i++) {
        if (state[i] == 0 && !dfs_topo(g, i, state, order, &pos)) return false;
    }
    return true;
}

/* ---------- d) All Simple Paths Between Two Nodes ---------- */
static void dfs_all_paths(const Graph *g, int u, int target,
                          bool *on_path, int *path, int depth,
                          bool show, long long *count) {
    on_path[u] = true;
    path[depth] = u;
    if (u == target) {
        (*count)++;
        if (show) {
            printf("  ");
            for (int i = 0; i <= depth; i++) {
                printf("%d%s", path[i], (i < depth) ? " -> " : "\n");
            }
        }
    } else {
        for (int e = g->head[u]; e != -1; e = g->nxt[e]) {
            int v = g->to[e];
            if (!on_path[v]) {
                dfs_all_paths(g, v, target, on_path, path, depth + 1, show, count);
            }
        }
    }
    on_path[u] = false;
}

/* ---------- e) Flood Fill (DFS + Color Simulation) ---------- */
static const int DR[4] = {-1, 1, 0, 0};
static const int DC[4] = {0, 0, -1, 1};

static const char *color_token(int c) {
    switch (c) {
        case 0: return "\033[40m..\033[0m";
        case 1: return "\033[47m\033[30m##\033[0m";
        case 2: return "\033[44m\033[97mBB\033[0m";
        case 3: return "\033[42m\033[30mGG\033[0m";
        case 4: return "\033[41m\033[97mRR\033[0m";
        case 5: return "\033[43m\033[30mYY\033[0m";
        default: return "??";
    }
}

static void print_grid(const int *grid, int rows, int cols) {
    for (int r = 0; r < rows; r++) {
        printf("  ");
        for (int c = 0; c < cols; c++) {
            printf("%s", color_token(grid[r * cols + c]));
        }
        putchar('\n');
    }
}

static void flood_sim_dfs(int *grid, int rows, int cols,
                          int r, int c, int target, int repl,
                          int *steps, int snap_every) {
    if (r < 0 || r >= rows || c < 0 || c >= cols) return;
    int idx = r * cols + c;
    if (grid[idx] != target) return;

    grid[idx] = repl;
    (*steps)++;
    if (snap_every > 0 && (*steps % snap_every == 0)) {
        printf("\n  [Step %d]\n", *steps);
        print_grid(grid, rows, cols);
    }
    for (int k = 0; k < 4; k++) {
        flood_sim_dfs(grid, rows, cols, r + DR[k], c + DC[k], target, repl, steps, snap_every);
    }
}

static int flood_fill_sim(int *grid, int rows, int cols, int sr, int sc, int repl, int snap_every) {
    int target = grid[sr * cols + sc];
    if (target == repl) return 0;
    int steps = 0;
    flood_sim_dfs(grid, rows, cols, sr, sc, target, repl, &steps, snap_every);
    return steps;
}

static void flood_fast_dfs(int *grid, int rows, int cols,
                           int r, int c, int target, int repl, long long *steps) {
    if (r < 0 || r >= rows || c < 0 || c >= cols) return;
    int idx = r * cols + c;
    if (grid[idx] != target) return;
    grid[idx] = repl;
    (*steps)++;
    flood_fast_dfs(grid, rows, cols, r - 1, c, target, repl, steps);
    flood_fast_dfs(grid, rows, cols, r + 1, c, target, repl, steps);
    flood_fast_dfs(grid, rows, cols, r, c - 1, target, repl, steps);
    flood_fast_dfs(grid, rows, cols, r, c + 1, target, repl, steps);
}

/* ---------- Demos & Benchmarks ---------- */
static void run_demos(void) {
    printf("=== DEMO a) Binary Tree Traversals (N=7) ===\n");
    Node *root = build_balanced(1, 7);
    printf("  Preorder:  "); print_preorder(root);  putchar('\n');
    printf("  Inorder:   "); print_inorder(root);   putchar('\n');
    printf("  Postorder: "); print_postorder(root); putchar('\n');
    free_tree(root);

    printf("\n=== DEMO b) Cycle Detection ===\n");
    bool vis[10]; unsigned char state[10];

    Graph uTree = graph_create(3, 4);
    graph_add_undirected(&uTree, 0, 1);
    graph_add_undirected(&uTree, 1, 2);
    printf("  Undirected tree (0-1-2):       %s\n", has_cycle_undirected(&uTree, vis) ? "YES" : "NO");
    graph_free(&uTree);

    Graph uTri = graph_create(3, 6);
    graph_add_undirected(&uTri, 0, 1);
    graph_add_undirected(&uTri, 1, 2);
    graph_add_undirected(&uTri, 2, 0);
    printf("  Undirected triangle (0-1-2-0): %s\n", has_cycle_undirected(&uTri, vis) ? "YES" : "NO");
    graph_free(&uTri);

    Graph dDag = graph_create(4, 4);
    graph_add_edge(&dDag, 0, 1); graph_add_edge(&dDag, 0, 2);
    graph_add_edge(&dDag, 1, 3); graph_add_edge(&dDag, 2, 3);
    printf("  Directed diamond DAG:          %s\n", has_cycle_directed(&dDag, state) ? "YES" : "NO");
    graph_free(&dDag);

    Graph dCyc = graph_create(4, 3);
    graph_add_edge(&dCyc, 0, 1); graph_add_edge(&dCyc, 2, 3); graph_add_edge(&dCyc, 3, 2);
    printf("  Directed disconnected cycle:   %s\n", has_cycle_directed(&dCyc, state) ? "YES" : "NO");
    graph_free(&dCyc);

    Graph dSelf = graph_create(1, 1);
    graph_add_edge(&dSelf, 0, 0);
    printf("  Directed self-loop (0->0):     %s\n", has_cycle_directed(&dSelf, state) ? "YES" : "NO");
    graph_free(&dSelf);

    printf("\n=== DEMO c) Topological Sort (DAG) ===\n");
    Graph dag = graph_create(6, 6);
    graph_add_edge(&dag, 5, 2); graph_add_edge(&dag, 5, 0);
    graph_add_edge(&dag, 4, 0); graph_add_edge(&dag, 4, 1);
    graph_add_edge(&dag, 2, 3); graph_add_edge(&dag, 3, 1);
    int order[6];
    if (topo_sort(&dag, state, order)) {
        printf("  Order: ");
        for (int i = 0; i < 6; i++) printf("%d ", order[i]);
        putchar('\n');
    }
    graph_free(&dag);

    Graph notDag = graph_create(3, 3);
    graph_add_edge(&notDag, 0, 1); graph_add_edge(&notDag, 1, 2); graph_add_edge(&notDag, 2, 0);
    printf("  Cyclic graph check: %s\n", topo_sort(&notDag, state, order) ? "OK" : "Cycle detected (not a DAG)");
    graph_free(&notDag);

    printf("\n=== DEMO d) All Simple Paths (0 -> 3) ===\n");
    Graph pDemo = graph_create(4, 7);
    graph_add_edge(&pDemo, 0, 1); graph_add_edge(&pDemo, 0, 2); graph_add_edge(&pDemo, 0, 3);
    graph_add_edge(&pDemo, 1, 2); graph_add_edge(&pDemo, 2, 1);
    graph_add_edge(&pDemo, 1, 3); graph_add_edge(&pDemo, 2, 3);
    bool on_path[4] = {false};
    int path[4];
    long long pcnt = 0;
    dfs_all_paths(&pDemo, 0, 3, on_path, path, 0, true, &pcnt);
    printf("  Total paths: %lld\n", pcnt);
    graph_free(&pDemo);

    printf("\n=== DEMO e) Flood Fill Color Simulation (8x8) ===\n");
    int grid[64] = {
        1,1,1,1,1,1,1,1,
        1,0,0,0,1,0,0,1,
        1,0,0,0,1,0,0,1,
        1,0,0,1,0,0,0,1,
        1,1,1,0,0,0,1,1,
        1,2,2,0,0,1,5,1,
        1,2,2,2,1,5,5,1,
        1,1,1,1,1,1,1,1
    };
    printf("  Legend: %s empty  %s wall  %s blue  %s green  %s red  %s yellow\n",
           color_token(0), color_token(1), color_token(2),
           color_token(3), color_token(4), color_token(5));
    printf("\n  [Initial Grid]\n");
    print_grid(grid, 8, 8);

    int f1 = flood_fill_sim(grid, 8, 8, 1, 1, 3, 0);
    printf("\n  [After Fill 1: (1,1) -> Green, %d cells]\n", f1);
    print_grid(grid, 8, 8);

    printf("\n  [Fill 2 Simulation: (3,4) -> Red, snapshot every 4 steps]");
    int f2 = flood_fill_sim(grid, 8, 8, 3, 4, 4, 4);
    printf("\n  [Final Grid: %d cells filled in Fill 2]\n", f2);
    print_grid(grid, 8, 8);
}

static void run_benchmarks(void) {
    const int N_TREE = 32767, R_TREE = 200;
    const int V = 2000, R_GRAPH = 200;
    const int M = 12, R_PATHS = 20;
    const int DIM = 32, R_FLOOD = 200;

    printf("\n=== BENCHMARKS (C) ===\n");

    /* a) Tree traversals */
    Node *tree = build_balanced(1, N_TREE);
    long long acc;
    double t0;

    acc = 0; t0 = now_ms();
    for (int i = 0; i < R_TREE; i++) sum_preorder(tree, &acc);
    printf("%-24s %10.4f ms  (checksum: %lld)\n", "a) Preorder (200x)", now_ms() - t0, acc);

    acc = 0; t0 = now_ms();
    for (int i = 0; i < R_TREE; i++) sum_inorder(tree, &acc);
    printf("%-24s %10.4f ms  (checksum: %lld)\n", "a) Inorder (200x)", now_ms() - t0, acc);

    acc = 0; t0 = now_ms();
    for (int i = 0; i < R_TREE; i++) sum_postorder(tree, &acc);
    printf("%-24s %10.4f ms  (checksum: %lld)\n", "a) Postorder (200x)", now_ms() - t0, acc);
    free_tree(tree);

    /* b) Cycle detection */
    Graph uBench = graph_create(V, 2 * V);
    for (int i = 1; i < V; i++) graph_add_undirected(&uBench, (i - 1) / 2, i);

    Graph dBench = graph_create(V, 3 * V);
    for (int i = 0; i < V; i++) {
        if (2 * i + 1 < V) graph_add_edge(&dBench, i, 2 * i + 1);
        if (2 * i + 2 < V) graph_add_edge(&dBench, i, 2 * i + 2);
        if (4 * i + 3 < V) graph_add_edge(&dBench, i, 4 * i + 3);
    }

    bool *vis = (bool *)malloc((size_t)V * sizeof(bool));
    unsigned char *state = (unsigned char *)malloc((size_t)V);

    acc = 0; t0 = now_ms();
    for (int i = 0; i < R_GRAPH; i++) acc += has_cycle_undirected(&uBench, vis) ? 1 : 0;
    printf("%-24s %10.4f ms  (checksum: %lld)\n", "b) Undir cycle (200x)", now_ms() - t0, acc);

    acc = 0; t0 = now_ms();
    for (int i = 0; i < R_GRAPH; i++) acc += has_cycle_directed(&dBench, state) ? 1 : 0;
    printf("%-24s %10.4f ms  (checksum: %lld)\n", "b) Dir cycle (200x)", now_ms() - t0, acc);

    /* c) Topological sort */
    int *order = (int *)malloc((size_t)V * sizeof(int));
    acc = 0; t0 = now_ms();
    for (int i = 0; i < R_GRAPH; i++) {
        if (topo_sort(&dBench, state, order)) acc += order[0] + order[V - 1];
    }
    printf("%-24s %10.4f ms  (checksum: %lld)\n", "c) Topo sort (200x)", now_ms() - t0, acc);

    free(vis); free(state); free(order);
    graph_free(&uBench); graph_free(&dBench);

    /* d) All paths (12 chained diamonds -> 4096 paths) */
    int pV = 3 * M + 1;
    Graph pBench = graph_create(pV, 4 * M);
    for (int i = 0; i < M; i++) {
        int b = 3 * i, m = 3 * (i + 1);
        graph_add_edge(&pBench, b, b + 1);
        graph_add_edge(&pBench, b, b + 2);
        graph_add_edge(&pBench, b + 1, m);
        graph_add_edge(&pBench, b + 2, m);
    }
    bool *on_path = (bool *)calloc((size_t)pV, sizeof(bool));
    int *path = (int *)malloc((size_t)pV * sizeof(int));
    acc = 0; t0 = now_ms();
    for (int i = 0; i < R_PATHS; i++) {
        dfs_all_paths(&pBench, 0, pV - 1, on_path, path, 0, false, &acc);
    }
    printf("%-24s %10.4f ms  (checksum: %lld)\n", "d) All paths (20x)", now_ms() - t0, acc);
    free(on_path); free(path); graph_free(&pBench);

    /* e) Flood Fill (32x32 uniform grid) */
    int *grid = (int *)calloc((size_t)(DIM * DIM), sizeof(int));
    acc = 0; t0 = now_ms();
    for (int i = 0; i < R_FLOOD; i++) {
        int repl = (i % 2 == 0) ? 2 : 0;
        int target = grid[0];
        flood_fast_dfs(grid, DIM, DIM, 0, 0, target, repl, &acc);
    }
    printf("%-24s %10.4f ms  (checksum: %lld)\n", "e) Flood fill (200x)", now_ms() - t0, acc);
    free(grid);
}

int main(void) {
    run_demos();
    run_benchmarks();
    return 0;
}