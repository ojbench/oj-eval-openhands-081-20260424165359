
#include <iostream>
#include <vector>
#include <queue>
#include <algorithm>
#include <cstring>
using namespace std;

class MaxFlowSolver {
private:
    struct Edge {
        int to, cap, rev;
    };
    
    vector<vector<Edge>> graph;
    vector<int> level, iter;
    int n;
    
    void bfs(int s) {
        level.assign(n, -1);
        queue<int> q;
        level[s] = 0;
        q.push(s);
        
        while (!q.empty()) {
            int v = q.front();
            q.pop();
            for (const Edge& e : graph[v]) {
                if (e.cap > 0 && level[e.to] < 0) {
                    level[e.to] = level[v] + 1;
                    q.push(e.to);
                }
            }
        }
    }
    
    int dfs(int v, int t, int f) {
        if (v == t) return f;
        for (int& i = iter[v]; i < graph[v].size(); i++) {
            Edge& e = graph[v][i];
            if (e.cap > 0 && level[v] < level[e.to]) {
                int d = dfs(e.to, t, min(f, e.cap));
                if (d > 0) {
                    e.cap -= d;
                    graph[e.to][e.rev].cap += d;
                    return d;
                }
            }
        }
        return 0;
    }
    
public:
    MaxFlowSolver(int n) : n(n) {
        graph.resize(n);
    }
    
    void add_edge(int from, int to, int cap) {
        graph[from].push_back({to, cap, (int)graph[to].size()});
        graph[to].push_back({from, 0, (int)graph[from].size() - 1});
    }
    
    void add_undirected_edge(int from, int to, int cap) {
        add_edge(from, to, cap);
        add_edge(to, from, cap);
    }
    
    int max_flow(int s, int t) {
        int flow = 0;
        while (true) {
            bfs(s);
            if (level[t] < 0) return flow;
            iter.assign(n, 0);
            while (true) {
                int f = dfs(s, t, 1e9);
                if (f == 0) break;
                flow += f;
            }
        }
    }
    
    void get_min_cut(int s, vector<bool>& cut) {
        cut.assign(n, false);
        queue<int> q;
        q.push(s);
        cut[s] = true;
        
        while (!q.empty()) {
            int v = q.front();
            q.pop();
            for (const Edge& e : graph[v]) {
                if (e.cap > 0 && !cut[e.to]) {
                    cut[e.to] = true;
                    q.push(e.to);
                }
            }
        }
    }
};

class GomoryHuTree {
private:
    int n;
    vector<vector<int>> tree;
    vector<vector<int>> max_flow_matrix;
    
public:
    GomoryHuTree(int n) : n(n) {
        tree.resize(n, vector<int>(n, 0));
        max_flow_matrix.resize(n, vector<int>(n, 0));
    }
    
    vector<vector<int>> build(const vector<pair<int, int>>& edges) {
        // Initialize parent array for tree construction
        vector<int> parent(n);
        for (int i = 1; i < n; i++) {
            parent[i] = 0;
        }
        
        // Build Gomory-Hu tree
        for (int s = 1; s < n; s++) {
            int t = parent[s];
            
            // Create flow network
            MaxFlowSolver solver(n);
            for (auto& edge : edges) {
                solver.add_undirected_edge(edge.first, edge.second, 1);
            }
            
            // Compute max flow and min cut
            int flow = solver.max_flow(s, t);
            
            // Get min cut
            vector<bool> cut;
            solver.get_min_cut(s, cut);
            
            // Update tree
            for (int i = 0; i < n; i++) {
                if (i != s && parent[i] == t && cut[i]) {
                    parent[i] = s;
                }
            }
            
            // Set tree edge weight
            tree[s][t] = tree[t][s] = flow;
        }
        
        // Compute all-pairs max flow from tree
        for (int i = 0; i < n; i++) {
            for (int j = i + 1; j < n; j++) {
                max_flow_matrix[i][j] = max_flow_matrix[j][i] = get_tree_max_flow(i, j);
            }
        }
        
        return max_flow_matrix;
    }
    
private:
    int get_tree_max_flow(int u, int v) {
        // Find minimum edge weight on path from u to v in tree
        int min_flow = 1e9;
        vector<bool> visited(n, false);
        queue<int> q;
        vector<int> parent(n, -1);
        
        q.push(u);
        visited[u] = true;
        
        while (!q.empty() && !visited[v]) {
            int curr = q.front();
            q.pop();
            
            for (int next = 0; next < n; next++) {
                if (tree[curr][next] > 0 && !visited[next]) {
                    visited[next] = true;
                    parent[next] = curr;
                    q.push(next);
                    if (next == v) break;
                }
            }
        }
        
        // Find minimum edge weight on the path
        int curr = v;
        while (curr != u && parent[curr] != -1) {
            min_flow = min(min_flow, tree[curr][parent[curr]]);
            curr = parent[curr];
        }
        
        return min_flow;
    }
};

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    
    int n, m;
    cin >> n >> m;
    
    vector<pair<int, int>> edges;
    
    for (int i = 0; i < m; i++) {
        int a, b;
        cin >> a >> b;
        a--; b--;
        edges.push_back({a, b});
    }
    
    GomoryHuTree ght(n);
    vector<vector<int>> max_flows = ght.build(edges);
    
    long long total = 0;
    for (int a = 0; a < n; a++) {
        for (int b = a + 1; b < n; b++) {
            total += max_flows[a][b];
        }
    }
    
    cout << total << endl;
    
    return 0;
}
