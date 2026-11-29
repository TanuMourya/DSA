class Solution {
public:
    int minCostConnectPoints(vector<vector<int>>& points) {
        int n=points.size();
        priority_queue<vector<int>,vector<vector<int>>,greater<vector<int>>>pq;
        vector<int>parent(n,-1);
        vector<bool>inmst(n,false);
        pq.push({0,0,-1});
        int sum=0;
        while(!pq.empty()){
            vector<int>p=pq.top();
            pq.pop();
            int wt=p[0];
            int node=p[1];
            int par=p[2];
            if(inmst[node])continue;
            parent[node]=par;
            sum+=wt;
            inmst[node]=true;
            for(int i = 0; i < n; i++) {

                if(!inmst[i]) {

                    int x1 = points[node][0];
                    int y1 = points[node][1];

                    int x2 = points[i][0];
                    int y2 = points[i][1];

                    int dist = abs(x1-x2) + abs(y1-y2);

                    pq.push({dist, i, node});
                }
            }    
        }
        return sum;
    }
};