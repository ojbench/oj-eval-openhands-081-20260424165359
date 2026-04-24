
#include <iostream>
#include <vector>
#include <queue>
#include <algorithm>
#include <cstring>
using namespace std;

class EdgeDisjointPathsSolver {
private:
    struct Edge {
        int to, rev;
        bool used;
    };
    
    vector<vector<Edge>> graph;
    vector<int> parent, parent_edge;
    int n;
    
    bool bfs(int s, int t) {
        parent.assign(n, -1);
        parent_edge.assign(n, -1);
        queue<int> q;
        q.push(s);
        parent[s] = s;
        
        while (!q.empty()) {
            int v = q.front();
            q.pop();
            for (int i = 0; i < graph[v].size(); i++) {
                Edge& e = graph[v][i];
                if (!e.used && parent[e.to] == -1) {
                    parent[e.to] = v;
                    parent_edge[e.to] = i;
                    if (e.to == t) return true;
                    q.push(e.to);
                }
            }
        }
        return false;
    }
    
public:
    EdgeDisjointPathsSolver(int n) : n(n) {
        graph.resize(n);
    }
    
    void add_undirected_edge(int from, int to) {
        graph[from].push_back({to, (int)graph[to].size(), false});
        graph[to].push_back({from, (int)graph[from].size() - 1, false});
    }
    
    int max_edge_disjoint_paths(int s, int t) {
        int flow = 0;
        while (bfs(s, t)) {
            flow++;
            // Mark the path as used
            int v = t;
            while (v != s) {
                int u = parent[v];
                int edge_idx = parent_edge[v];
                graph[u][edge_idx].used = true;
                graph[v][graph[u][edge_idx].rev].used = true;
                v = u;
            }
        }
        return flow;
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
    
    long long total = 0;
    
    // Calculate max flow for all pairs a < b
    for (int a = 0; a < n; a++) {
        for (int b = a + 1; b < n; b++) {
            EdgeDisjointPathsSolver solver(n);
            for (auto& edge : edges) {
                solver.add_undirected_edge(edge.first, edge.second);
            }
            int flow = solver.max_edge_disjoint_paths(a, b);
            total += flow;
        }
    }
    
    cout << total << endl;
    
    return 0;
}
