import os
import random
import sys


def generate_single_case(
    n_min=6, n_max=12, disconnected_prob=0.25, seed=None
):
    """產生單筆 Problem 2 測資的圖形與安全出口列表。"""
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

    # 1. 決定連通分量（保留一定機率產生無法到達出口的孤立區塊）
    all_nodes = list(range(num_vertices))
    if random.random() < disconnected_prob and num_vertices >= 5:
        isolated_count = random.randint(1, 2)
        isolated_nodes = set(random.sample(all_nodes, isolated_count))
        main_nodes = [v for v in all_nodes if v not in isolated_nodes]
    else:
        isolated_nodes = set()
        main_nodes = all_nodes

    # 建立主連通區塊的隨機生成樹
    for i in range(1, len(main_nodes)):
        u = main_nodes[i]
        v = main_nodes[random.randint(0, i - 1)]
        add_edge(u, v, random.randint(1, 10))

    # 2. 刻意製造四條 Tie-breaking 規則的測試陷阱
    exits = []
    if len(main_nodes) >= 6:
        # 挑選兩個不同編號的出口 ex1 < ex2，以及中間測試節點
        picked = random.sample(main_nodes, 6)
        ex1, ex2 = min(picked[0], picked[1]), max(picked[0], picked[1])
        u_tie_exit, mid_a, mid_b, u_tie_edge = picked[2], picked[3], picked[4], picked[5]

        exits.extend([ex1, ex2])

        # 陷阱 A（規則 2）：u_tie_exit 到 ex1 與 ex2 距離完全相同 -> 應選較小的 ex1
        w_same = random.randint(3, 9)
        add_edge(u_tie_exit, ex1, w_same)
        add_edge(u_tie_exit, ex2, w_same)

        # 陷阱 B（規則 3 & 4）：u_tie_edge 到 ex1 有多條同距離路徑
        # 路徑 1: u_tie_edge -> mid_a -> ex1 (2 條邊, 總重 w1 + w2)
        # 路徑 2: u_tie_edge -> mid_b -> ex1 (2 條邊, 總重 w1 + w2 -> 比 mid_a 與 mid_b 字典序)
        # 路徑 3: u_tie_edge -> ex1          (1 條邊, 總重 w1 + w2 -> 邊數較少勝出)
        w1, w2 = random.randint(2, 6), random.randint(2, 6)
        add_edge(u_tie_edge, mid_a, w1)
        add_edge(mid_a, ex1, w2)
        add_edge(u_tie_edge, mid_b, w1)
        add_edge(mid_b, ex1, w2)
        add_edge(u_tie_edge, ex1, w1 + w2)
    else:
        exits.append(random.choice(main_nodes))

    # 3. 隨機補充額外道路（僅在各自連通區塊內加邊，維持孤立區塊不可達）
    extra_edges = random.randint(num_vertices // 2, num_vertices * 2)
    for _ in range(extra_edges):
        u, v = random.sample(main_nodes, 2)
        add_edge(u, v, random.randint(1, 15))

    if len(isolated_nodes) >= 2:
        iso_list = list(isolated_nodes)
        add_edge(iso_list[0], iso_list[1], random.randint(1, 10))

    random.shuffle(edges)

    # 4. 補充安全出口並刻意加入「重複的出口編號」測試去重能力
    more_k = random.randint(0, max(1, len(main_nodes) // 3))
    exits.extend(random.choices(main_nodes, k=more_k))
    if exits:
        # 刻意複製 1~2 個已存在的出口
        exits.extend(random.choices(exits, k=random.randint(1, 2)))
    random.shuffle(exits)

    return num_vertices, edges, exits


def format_input(num_vertices, edges, exits):
    """將測資轉成 Problem 2 標準輸入字串。"""
    lines = [str(num_vertices), str(len(edges))]
    for u, v, w in edges:
        lines.append(f"{u} {v} {w}")
    lines.append(str(len(exits)))
    for ex in exits:
        lines.append(str(ex))
    return "\n".join(lines) + "\n"


def solve_testcase(num_vertices, edges, exits):
    """使用暴力 DFS 窮舉所有簡單路徑，依 Problem 2 四條規則計算標準答案。"""
    adj = [{} for _ in range(num_vertices)]
    for u, v, w in edges:
        if u == v:
            continue
        if v not in adj[u] or w < adj[u][v]:
            adj[u][v] = w
            adj[v][u] = w

    unique_exits = sorted(set(exits))
    exit_set = set(unique_exits)

    def find_best_evacuation(start_node):
        # 若出發點本身就是安全出口，距離為 0、出口為自己、路徑為 [start_node]
        if start_node in exit_set:
            return (0, start_node, 0, [start_node])

        best_key = None  # 格式: (total_dist, exit_id, edge_count, path_list)
        visited = [False] * num_vertices
        visited[start_node] = True
        path = [start_node]

        def dfs(u, curr_dist):
            nonlocal best_key
            if best_key is not None and curr_dist > best_key[0]:
                return

            if u in exit_set:
                cand_key = (curr_dist, u, len(path) - 1, list(path))
                if best_key is None or cand_key < best_key:
                    best_key = cand_key
                # 因為所有邊權重皆為正整數，抵達一個出口後繼續往下走距離只會嚴格變大，可直接返回
                return

            for v in sorted(adj[u].keys()):
                if not visited[v]:
                    visited[v] = True
                    path.append(v)
                    dfs(v, curr_dist + adj[u][v])
                    path.pop()
                    visited[v] = False

        dfs(start_node, 0)
        return best_key

    blocks = []
    for loc in range(num_vertices):
        res = find_best_evacuation(loc)
        if res is None:
            blocks.append(
                f"Location {loc}:\n"
                f"Nearest Exit: None\n"
                f"Path:\nNone\n"
                f"Distance: -1\n"
            )
        else:
            dist, ex_id, _, p = res
            path_str = " -> ".join(map(str, p))
            blocks.append(
                f"Location {loc}:\n"
                f"Nearest Exit: {ex_id}\n"
                f"Path:\n{path_str}\n"
                f"Distance: {dist}\n"
            )

    return "\n".join(blocks)


def generate_batch(num_cases, out_dir=".", base_seed=2000):
    os.makedirs(out_dir, exist_ok=True)
    for idx in range(1, num_cases + 1):
        num_vertices, edges, exits = generate_single_case(seed=base_seed + idx)
        in_text = format_input(num_vertices, edges, exits)
        ans_text = solve_testcase(num_vertices, edges, exits)

        in_path = os.path.join(out_dir, f"{idx}.in")
        ans_path = os.path.join(out_dir, f"{idx}.ans")

        with open(in_path, "w", encoding="ascii", newline="\n") as f_in:
            f_in.write(in_text)
        with open(ans_path, "w", encoding="ascii", newline="\n") as f_ans:
            f_ans.write(ans_text)

    print(f"Generated {num_cases} test cases (1.in/.ans ~ {num_cases}.in/.ans) in '{out_dir}'.")


if __name__ == "__main__":
    # 用法: python gen2.py [測資組數 N] [輸出資料夾(選填)] [起始種子(選填)]
    n_cases = int(sys.argv[1]) if len(sys.argv) > 1 else 20
    output_dir = sys.argv[2] if len(sys.argv) > 2 else "tests2"
    seed_start = int(sys.argv[3]) if len(sys.argv) > 3 else 2000
    generate_batch(n_cases, out_dir=output_dir, base_seed=seed_start)