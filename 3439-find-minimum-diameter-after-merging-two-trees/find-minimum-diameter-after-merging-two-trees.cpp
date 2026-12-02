
class Solution {
public:

    pair<int,int> bfs(int src, vector<vector<int>>& adj) {

    int n = adj.size();

    vector<int> visited(n, 0);
    queue<int> q;

    q.push(src);
    visited[src] = 1;

    int farthest = src;
    int level = 0;

    while(!q.empty()) {

        int sz = q.size();

        for(int i = 0; i < sz; i++) {

            int node = q.front();
            q.pop();

            farthest = node;

            for(auto &neigh : adj[node]) {

                if(!visited[neigh]) {
                    visited[neigh] = 1;
                    q.push(neigh);
                }
            }
        }

        level++;
    }

    return {farthest, level - 1};
}
    int diameter(vector<vector<int>>& edges) {

        int n = edges.size() + 1;

        vector<vector<int>> adj(n);

        for(auto &e : edges) {

            int u = e[0];
            int v = e[1];

            adj[u].push_back(v);
            adj[v].push_back(u);
        }
        auto p = bfs(0, adj);
        auto q = bfs(p.first, adj);

        return q.second;
    }

    int minimumDiameterAfterMerge(vector<vector<int>>& edges1,
                                  vector<vector<int>>& edges2) {

        int d1 = diameter(edges1);
        int d2 = diameter(edges2);

        int r1 = (d1 + 1) / 2;
        int r2 = (d2 + 1) / 2;

        int merged = r1 + r2 + 1;

        return max({d1, d2, merged});
    }
};
