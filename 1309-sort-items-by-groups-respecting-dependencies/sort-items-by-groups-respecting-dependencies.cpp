
class Solution {
public:
    vector<int> topo(vector<vector<int>>& adj, vector<int>& indegree) {
        queue<int> q;
        vector<int> ans;

        for(int i = 0; i < adj.size(); i++) {
            if(indegree[i] == 0)
                q.push(i);
        }

        while(!q.empty()) {
            int node = q.front();
            q.pop();

            ans.push_back(node);

            for(int x : adj[node]) {
                indegree[x]--;

                if(indegree[x] == 0)
                    q.push(x);
            }
        }

        return ans;
    }

    vector<int> sortItems(int n, int m, vector<int>& group,
                          vector<vector<int>>& beforeItems) {

        for(int i = 0; i < n; i++) {
            if(group[i] == -1)
                group[i] = m++;
        }

        vector<vector<int>> itemGraph(n);
        vector<vector<int>> groupGraph(m);

        vector<int> itemIndegree(n, 0);
        vector<int> groupIndegree(m, 0);

        for(int i = 0; i < n; i++) {
            for(int x : beforeItems[i]) {

                itemGraph[x].push_back(i);
                itemIndegree[i]++;

                if(group[x] != group[i]) {
                    groupGraph[group[x]].push_back(group[i]);
                    groupIndegree[group[i]]++;
                }
            }
        }

        vector<int> itemOrder = topo(itemGraph, itemIndegree);
        vector<int> groupOrder = topo(groupGraph, groupIndegree);

        if(itemOrder.size() != n || groupOrder.size() != m)
            return {};

        vector<vector<int>> itemsInGroup(m);

        for(int x : itemOrder) {
            itemsInGroup[group[x]].push_back(x);
        }

        vector<int> ans;

        for(int g : groupOrder) {
            for(int x : itemsInGroup[g]) {
                ans.push_back(x);
            }
        }

        return ans;
    }
};
