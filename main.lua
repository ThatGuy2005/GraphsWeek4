-- Timer helper (CPU time in milliseconds)
local function now_ms()
    return os.clock() * 1000.0
end

-- Graph helpers (accept 0-based vertex IDs to match other languages)
local function make_graph(n)
    local adj = {}
    for i = 1, n do adj[i] = {} end
    return adj
end

local function add_edge(adj, u, v)
    local row = adj[u + 1]
    row[#row + 1] = v + 1
end

local function add_undirected(adj, u, v)
    add_edge(adj, u, v)
    add_edge(adj, v, u)
end

-- a) Binary Tree Traversals
local function build_balanced(lo, hi)
    if lo > hi then return nil end
    local mid = lo + math.floor((hi - lo) / 2)
    return {
        val = mid,
        left = build_balanced(lo, mid - 1),
        right = build_balanced(mid + 1, hi)
    }
end

local function collect_preorder(n, out)
    if not n then return end
    out[#out + 1] = n.val
    collect_preorder(n.left, out)
    collect_preorder(n.right, out)
end

local function collect_inorder(n, out)
    if not n then return end
    collect_inorder(n.left, out)
    out[#out + 1] = n.val
    collect_inorder(n.right, out)
end

local function collect_postorder(n, out)
    if not n then return end
    collect_postorder(n.left, out)
    collect_postorder(n.right, out)
    out[#out + 1] = n.val
end

local function sum_preorder(n, acc)
    if not n then return acc end
    acc = acc + n.val
    acc = sum_preorder(n.left, acc)
    return sum_preorder(n.right, acc)
end

local function sum_inorder(n, acc)
    if not n then return acc end
    acc = sum_inorder(n.left, acc)
    acc = acc + n.val
    return sum_inorder(n.right, acc)
end

local function sum_postorder(n, acc)
    if not n then return acc end
    acc = sum_postorder(n.left, acc)
    acc = sum_postorder(n.right, acc)
    return acc + n.val
end

-- b) Cycle Detection
local function has_cycle_undirected(adj, vis)
    local n = #adj
    for i = 1, n do vis[i] = false end

    local function dfs(u, parent)
        vis[u] = true
        local nbrs = adj[u]
        for i = 1, #nbrs do
            local v = nbrs[i]
            if not vis[v] then
                if dfs(v, u) then return true end
            elseif v ~= parent then
                return true
            end
        end
        return false
    end

    for i = 1, n do
        if not vis[i] and dfs(i, 0) then return true end
    end
    return false
end

local function has_cycle_directed(adj, state)
    local n = #adj
    for i = 1, n do state[i] = 0 end

    local function dfs(u)
        state[u] = 1
        local nbrs = adj[u]
        for i = 1, #nbrs do
            local v = nbrs[i]
            if state[v] == 1 then return true end
            if state[v] == 0 and dfs(v) then return true end
        end
        state[u] = 2
        return false
    end

    for i = 1, n do
        if state[i] == 0 and dfs(i) then return true end
    end
    return false
end

-- c) Topological Sort (DFS)
local function topo_sort(adj, state, order)
    local n = #adj
    for i = 1, n do state[i] = 0 end
    local pos = n

    local function dfs(u)
        state[u] = 1
        local nbrs = adj[u]
        for i = 1, #nbrs do
            local v = nbrs[i]
            if state[v] == 1 then return false end
            if state[v] == 0 and not dfs(v) then return false end
        end
        state[u] = 2
        order[pos] = u - 1 -- store 0-based vertex ID
        pos = pos - 1
        return true
    end

    for i = 1, n do
        if state[i] == 0 and not dfs(i) then return false end
    end
    return true
end

-- d) All Simple Paths Between Two Nodes
local function all_paths_dfs(adj, start_v, target_v, show)
    local n = #adj
    local on_path = {}
    for i = 1, n do on_path[i] = false end
    local path = {}
    local count = 0

    local function dfs(u, depth)
        on_path[u] = true
        path[depth] = u - 1
        if u == target_v then
            count = count + 1
            if show then
                print("  " .. table.concat(path, " -> ", 1, depth))
            end
        else
            local nbrs = adj[u]
            for i = 1, #nbrs do
                local v = nbrs[i]
                if not on_path[v] then
                    dfs(v, depth + 1)
                end
            end
        end
        on_path[u] = false
    end

    dfs(start_v + 1, 1)
    return count
end

-- e) Flood Fill (DFS + Color Simulation)
local COLORS = {
    [0] = "\27[40m..\27[0m",
    [1] = "\27[47m\27[30m##\27[0m",
    [2] = "\27[44m\27[97mBB\27[0m",
    [3] = "\27[42m\27[30mGG\27[0m",
    [4] = "\27[41m\27[97mRR\27[0m",
    [5] = "\27[43m\27[30mYY\27[0m"
}

local function print_grid(grid, rows, cols)
    for r = 1, rows do
        local line = { "  " }
        local base = (r - 1) * cols
        for c = 1, cols do
            line[#line + 1] = COLORS[grid[base + c]] or "??"
        end
        print(table.concat(line))
    end
end

local function flood_fill_sim(grid, rows, cols, sr, sc, repl, snap_every)
    local target = grid[(sr - 1) * cols + sc]
    if target == repl then return 0 end
    local steps = 0

    local function dfs(r, c)
        if r < 1 or r > rows or c < 1 or c > cols then return end
        local idx = (r - 1) * cols + c
        if grid[idx] ~= target then return end
        grid[idx] = repl
        steps = steps + 1
        if snap_every > 0 and (steps % snap_every == 0) then
            print(string.format("\n  [Step %d]", steps))
            print_grid(grid, rows, cols)
        end
        dfs(r - 1, c)
        dfs(r + 1, c)
        dfs(r, c - 1)
        dfs(r, c + 1)
    end

    dfs(sr, sc)
    return steps
end

local function flood_fast(grid, rows, cols, r, c, target, repl, steps)
    if r < 1 or r > rows or c < 1 or c > cols then return steps end
    local idx = (r - 1) * cols + c
    if grid[idx] ~= target then return steps end
    grid[idx] = repl
    steps = steps + 1
    steps = flood_fast(grid, rows, cols, r - 1, c, target, repl, steps)
    steps = flood_fast(grid, rows, cols, r + 1, c, target, repl, steps)
    steps = flood_fast(grid, rows, cols, r, c - 1, target, repl, steps)
    return flood_fast(grid, rows, cols, r, c + 1, target, repl, steps)
end

-- Demos
local function run_demos()
    print("=== DEMO a) Binary Tree Traversals (N=7) ===")
    local root = build_balanced(1, 7)
    local pre, ino, post = {}, {}, {}
    collect_preorder(root, pre)
    collect_inorder(root, ino)
    collect_postorder(root, post)
    print("  Preorder:  " .. table.concat(pre, " "))
    print("  Inorder:   " .. table.concat(ino, " "))
    print("  Postorder: " .. table.concat(post, " "))

    print("\n=== DEMO b) Cycle Detection ===")
    local vis, state = {}, {}

    local uTree = make_graph(3)
    add_undirected(uTree, 0, 1); add_undirected(uTree, 1, 2)
    print("  Undirected tree (0-1-2):       " .. (has_cycle_undirected(uTree, vis) and "YES" or "NO"))

    local uTri = make_graph(3)
    add_undirected(uTri, 0, 1); add_undirected(uTri, 1, 2); add_undirected(uTri, 2, 0)
    print("  Undirected triangle (0-1-2-0): " .. (has_cycle_undirected(uTri, vis) and "YES" or "NO"))

    local dDag = make_graph(4)
    add_edge(dDag, 0, 1); add_edge(dDag, 0, 2); add_edge(dDag, 1, 3); add_edge(dDag, 2, 3)
    print("  Directed diamond DAG:          " .. (has_cycle_directed(dDag, state) and "YES" or "NO"))

    local dCyc = make_graph(4)
    add_edge(dCyc, 0, 1); add_edge(dCyc, 2, 3); add_edge(dCyc, 3, 2)
    print("  Directed disconnected cycle:   " .. (has_cycle_directed(dCyc, state) and "YES" or "NO"))

    local dSelf = make_graph(1)
    add_edge(dSelf, 0, 0)
    print("  Directed self-loop (0->0):     " .. (has_cycle_directed(dSelf, state) and "YES" or "NO"))

    print("\n=== DEMO c) Topological Sort (DAG) ===")
    local dag = make_graph(6)
    add_edge(dag, 5, 2); add_edge(dag, 5, 0)
    add_edge(dag, 4, 0); add_edge(dag, 4, 1)
    add_edge(dag, 2, 3); add_edge(dag, 3, 1)
    local order = {}
    if topo_sort(dag, state, order) then
        print("  Order: " .. table.concat(order, " "))
    end

    local notDag = make_graph(3)
    add_edge(notDag, 0, 1); add_edge(notDag, 1, 2); add_edge(notDag, 2, 0)
    print("  Cyclic graph check: " .. (topo_sort(notDag, state, order) and "OK" or "Cycle detected (not a DAG)"))

    print("\n=== DEMO d) All Simple Paths (0 -> 3) ===")
    local pDemo = make_graph(4)
    add_edge(pDemo, 0, 1); add_edge(pDemo, 0, 2); add_edge(pDemo, 0, 3)
    add_edge(pDemo, 1, 2); add_edge(pDemo, 2, 1)
    add_edge(pDemo, 1, 3); add_edge(pDemo, 2, 3)
    local pcnt = all_paths_dfs(pDemo, 0, 3, true)
    print("  Total paths: " .. pcnt)

    print("\n=== DEMO e) Flood Fill Color Simulation (8x8) ===")
    local grid = {
        1,1,1,1,1,1,1,1,
        1,0,0,0,1,0,0,1,
        1,0,0,0,1,0,0,1,
        1,0,0,1,0,0,0,1,
        1,1,1,0,0,0,1,1,
        1,2,2,0,0,1,5,1,
        1,2,2,2,1,5,5,1,
        1,1,1,1,1,1,1,1
    }
    print(string.format("  Legend: %s empty  %s wall  %s blue  %s green  %s red  %s yellow",
        COLORS[0], COLORS[1], COLORS[2], COLORS[3], COLORS[4], COLORS[5]))
    print("\n  [Initial Grid]")
    print_grid(grid, 8, 8)

    local f1 = flood_fill_sim(grid, 8, 8, 2, 2, 3, 0) -- (1,1) in 0-based
    print(string.format("\n  [After Fill 1: (1,1) -> Green, %d cells]", f1))
    print_grid(grid, 8, 8)

    print("\n  [Fill 2 Simulation: (3,4) -> Red, snapshot every 4 steps]")
    local f2 = flood_fill_sim(grid, 8, 8, 4, 5, 4, 4) -- (3,4) in 0-based
    print(string.format("\n  [Final Grid: %d cells filled in Fill 2]", f2))
    print_grid(grid, 8, 8)
end

-- Benchmarks
local function report(name, ms, acc)
    print(string.format("%-24s %10.4f ms  (checksum: %.0f)", name, ms, acc))
end

local function run_benchmarks()
    local N_TREE, R_TREE = 32767, 200
    local V, R_GRAPH = 2000, 200
    local M, R_PATHS = 12, 20
    local DIM, R_FLOOD = 32, 200

    print("\n=== BENCHMARKS (Lua) ===")

    local tree = build_balanced(1, N_TREE)
    local acc, t0

    acc = 0; t0 = now_ms()
    for _ = 1, R_TREE do acc = sum_preorder(tree, acc) end
    report("a) Preorder (200x)", now_ms() - t0, acc)

    acc = 0; t0 = now_ms()
    for _ = 1, R_TREE do acc = sum_inorder(tree, acc) end
    report("a) Inorder (200x)", now_ms() - t0, acc)

    acc = 0; t0 = now_ms()
    for _ = 1, R_TREE do acc = sum_postorder(tree, acc) end
    report("a) Postorder (200x)", now_ms() - t0, acc)

    local uBench = make_graph(V)
    for i = 1, V - 1 do add_undirected(uBench, math.floor((i - 1) / 2), i) end

    local dBench = make_graph(V)
    for i = 0, V - 1 do
        if 2 * i + 1 < V then add_edge(dBench, i, 2 * i + 1) end
        if 2 * i + 2 < V then add_edge(dBench, i, 2 * i + 2) end
        if 4 * i + 3 < V then add_edge(dBench, i, 4 * i + 3) end
    end

    local vis, state, order = {}, {}, {}

    acc = 0; t0 = now_ms()
    for _ = 1, R_GRAPH do
        if has_cycle_undirected(uBench, vis) then acc = acc + 1 end
    end
    report("b) Undir cycle (200x)", now_ms() - t0, acc)

    acc = 0; t0 = now_ms()
    for _ = 1, R_GRAPH do
        if has_cycle_directed(dBench, state) then acc = acc + 1 end
    end
    report("b) Dir cycle (200x)", now_ms() - t0, acc)

    acc = 0; t0 = now_ms()
    for _ = 1, R_GRAPH do
        if topo_sort(dBench, state, order) then acc = acc + order[1] + order[V] end
    end
    report("c) Topo sort (200x)", now_ms() - t0, acc)

    local pV = 3 * M + 1
    local pBench = make_graph(pV)
    for i = 0, M - 1 do
        local b, m = 3 * i, 3 * (i + 1)
        add_edge(pBench, b, b + 1)
        add_edge(pBench, b, b + 2)
        add_edge(pBench, b + 1, m)
        add_edge(pBench, b + 2, m)
    end
    acc = 0; t0 = now_ms()
    for _ = 1, R_PATHS do
        acc = acc + all_paths_dfs(pBench, 0, pV - 1, false)
    end
    report("d) All paths (20x)", now_ms() - t0, acc)

    local grid = {}
    for i = 1, DIM * DIM do grid[i] = 0 end
    acc = 0; t0 = now_ms()
    for i = 0, R_FLOOD - 1 do
        local repl = (i % 2 == 0) and 2 or 0
        acc = flood_fast(grid, DIM, DIM, 1, 1, grid[1], repl, acc)
    end
    report("e) Flood fill (200x)", now_ms() - t0, acc)
end

run_demos()
run_benchmarks()
