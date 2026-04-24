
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
    vector<pair<int, int>> original_edges;
    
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
        original_edges.push_back({from, to});
        // Add two directed edges for undirected edge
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
    
    void reset() {
        // Clear and rebuild graph
        graph.clear();
        graph.resize(n);
        for (auto& edge : original_edges) {
            add_edge(edge.first, edge.second, 1);
            add_edge(edge.second, edge.first, 1);
        }
    }
};

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    
    int n, m;
    cin >> n >> m;
    
    MaxFlowSolver solver(n);
    vector<pair<int, int>> edges;
    
    for (int i = 0; i < m; i++) {
        int a, b;
        cin >> a >> b;
        a--; b--;
        edges.push_back({a, b});
        solver.add_undirected_edge(a, b, 1);
    }
    
    long long total = 0;
    
    // Calculate max flow for all pairs a < b
    for (int a = 0; a < n; a++) {
        for (int b = a + 1; b < n; b++) {
            solver.reset();
            int flow = solver.max_flow(a, b);
            total += flow;
        }
    }
    
    cout << total << endl;
    
    return 0;
}
