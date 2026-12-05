import os
import random
import sys


def generate_single_case(
    n_min=6, n_max=12, q_count=15, disconnected_prob=0.2, seed=None
):
    """產生單筆測資的圖形結構與查詢列表。"""
    if seed is not None:
        random.seed(seed)

    num_vertices = random.randint(n_min, n_max)
    edges = []
    edge_set = set()

    def add_edge(u, v, w):
        if u == v:
            return
        pair = (min(u, v), max(u, v))
        if pair not in edge_set:
            edge_set.add(pair)
            edges.append((u, v, w))

    # 1. 建立基礎連通架構（保留一定機率產生孤立點以測試 "No Path"）
    active_nodes = list(range(num_vertices))
    if random.random() < disconnected_prob and num_vertices > 4:
        isolated = random.sample(active_nodes, random.randint(1, 2))
        connected_nodes = [v for v in active_nodes if v not in isolated]
    else:
        connected_nodes = active_nodes

    for i in range(1, len(connected_nodes)):
        u = connected_nodes[i]
        v = connected_nodes[random.randint(0, i - 1)]
        add_edge(u, v, random.randint(1, 10))

    # 2. 刻意製造「平行菱形陷阱」測試 Tie-breaking（距離平手、邊數平手、字典序）
    if len(connected_nodes) >= 5:
        a, b, c, d, _ = random.sample(connected_nodes, 5)
        w1, w2 = random.randint(2, 8), random.randint(2, 8)
        add_edge(a, b, w1)
        add_edge(b, d, w2)
        add_edge(a, c, w1)
        add_edge(c, d, w2)
        add_edge(a, d, w1 + w2)  # 總重相同但只需 1 條邊

    # 3. 隨機補充額外道路
    extra_edges = random.randint(num_vertices // 2, num_vertices * 2)
    for _ in range(extra_edges):
        u, v = random.sample(connected_nodes, 2)
        add_edge(u, v, random.randint(1, 20))

    random.shuffle(edges)

    # 4. 產生查詢（涵蓋 Mode 1, Mode 2 及退化邊界條件）
    queries = []
    for i in range(q_count):
        if i == 0:
            u = random.randint(0, num_vertices - 1)
            queries.append((1, u, u))
        elif i == 1:
            u, v = random.sample(range(num_vertices), 2)
            if random.choice([True, False]):
                queries.append((2, u, u, v))
            else:
                queries.append((2, u, v, v))
        else:
            mode = random.choice([1, 2])
            if mode == 1:
                u, v = random.sample(range(num_vertices), 2)
                queries.append((1, u, v))
            else:
                u, via, v = random.sample(range(num_vertices), 3)
                queries.append((2, u, via, v))

    return num_vertices, edges, queries


def format_input(num_vertices, edges, queries):
    """將測資資料轉成標準輸入字串。"""
    lines = [str(num_vertices), str(len(edges))]
    for u, v, w in edges:
        lines.append(f"{u} {v} {w}")
    lines.append(str(len(queries)))
    for q in queries:
        lines.append(" ".join(map(str, q)))
    return "\n".join(lines) + "\n"


def solve_testcase(num_vertices, edges, queries):
    """使用暴力 DFS 窮舉所有簡單路徑，依三條規則計算標準答案。"""
    adj = [{} for _ in range(num_vertices)]
    for u, v, w in edges:
        if u == v:
            continue
        if v not in adj[u] or w < adj[u][v]:
            adj[u][v] = w
            adj[v][u] = w

    def find_best_simple_path(src, dst):
        if src == dst:
            return (0, 0, [src])

        best_key = None  # (total_dist, edge_count, path_list)
        visited = [False] * num_vertices
        visited[src] = True
        path = [src]

        def dfs(u, curr_dist):
            nonlocal best_key
            if best_key is not None and curr_dist > best_key[0]:
                return
            if u == dst:
                cand_key = (curr_dist, len(path) - 1, list(path))
                if best_key is None or cand_key < best_key:
                    best_key = cand_key
                return
            for v in sorted(adj[u].keys()):
                if not visited[v]:
                    visited[v] = True
                    path.append(v)
                    dfs(v, curr_dist + adj[u][v])
                    path.pop()
                    visited[v] = False

        dfs(src, 0)
        return best_key

    out_blocks = []
    for q in queries:
        if q[0] == 1:
            _, start, dest = q
            res = find_best_simple_path(start, dest)
            if res is None:
                out_blocks.append("No Path\n")
            else:
                dist, _, p = res
                path_str = " -> ".join(map(str, p))
                out_blocks.append(f"Shortest Path:\n{path_str}\nTotal Distance: {dist}\n")
        elif q[0] == 2:
            _, start, via, dest = q
            res1 = find_best_simple_path(start, via)
            res2 = find_best_simple_path(via, dest)
            if res1 is None or res2 is None:
                out_blocks.append("No Path\n")
            else:
                dist1, _, p1 = res1
                dist2, _, p2 = res2
                full_path = p1 + p2[1:]
                path_str = " -> ".join(map(str, full_path))
                out_blocks.append(
                    f"Shortest Path:\n{path_str}\nTotal Distance: {dist1 + dist2}\n"
                )

    return "\n".join(out_blocks)


def generate_batch(num_cases, out_dir=".", base_seed=1000):
    os.makedirs(out_dir, exist_ok=True)
    for idx in range(1, num_cases + 1):
        num_vertices, edges, queries = generate_single_case(seed=base_seed + idx)
        in_text = format_input(num_vertices, edges, queries)
        ans_text = solve_testcase(num_vertices, edges, queries)

        in_path = os.path.join(out_dir, f"{idx}.in")
        ans_path = os.path.join(out_dir, f"{idx}.ans")

        # 使用 LF (\n) 換行寫入，避免 Windows CRLF 造成比對差異
        with open(in_path, "w", encoding="ascii", newline="\n") as f_in:
            f_in.write(in_text)
        with open(ans_path, "w", encoding="ascii", newline="\n") as f_ans:
            f_ans.write(ans_text)

    print(f"Generated {num_cases} test cases ({1}.in/.ans ~ {num_cases}.in/.ans) in '{out_dir}'.")


if __name__ == "__main__":
    # 用法: python gen.py [測資組數 N] [輸出資料夾(選填)] [起始種子(選填)]
    n_cases = int(sys.argv[1]) if len(sys.argv) > 1 else 10
    output_dir = sys.argv[2] if len(sys.argv) > 2 else "."
    seed_start = int(sys.argv[3]) if len(sys.argv) > 3 else 1000
    generate_batch(n_cases, out_dir=output_dir, base_seed=seed_start)