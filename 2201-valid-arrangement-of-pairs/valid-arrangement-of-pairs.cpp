
class Solution {
public:
    unordered_map<int, vector<int>> adj;
    unordered_map<int, int> indegree, outdegree;
    vector<int> path;

    void dfs(int node) {
        while (!adj[node].empty()) {
            int neigh = adj[node].back();
            adj[node].pop_back();

            dfs(neigh);
        }

        path.push_back(node);
    }

    vector<vector<int>> validArrangement(vector<vector<int>>& pairs) {

        for (auto &p : pairs) {
            int u = p[0];
            int v = p[1];

            adj[u].push_back(v);

            outdegree[u]++;
            indegree[v]++;
        }

        int start = pairs[0][0];

        // Find the starting node
        for (auto &p : pairs) {
            int u = p[0];

            if (outdegree[u] - indegree[u] == 1) {
                start = u;
                break;
            }
        }

        dfs(start);

        reverse(path.begin(), path.end());

        vector<vector<int>> ans;

        for (int i = 0; i + 1 < path.size(); i++) {
            ans.push_back({path[i], path[i + 1]});
        }

        return ans;
    }
};
