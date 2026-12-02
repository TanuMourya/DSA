class Solution {
public:
    vector<vector<int>>directions={{1,0},{0,1},{-1,0},{0,-1}};
    vector<vector<int>> highestPeak(vector<vector<int>>& isWater) {
        int m=isWater.size();
        int n=isWater[0].size();
        vector<vector<bool>>visited(m,vector<bool>(n,false));
        queue<pair<int,int>>q;
        for(int i=0;i<m;i++){
            for(int j=0;j<n;j++){
                if(isWater[i][j]==1){
                    isWater[i][j]=0;
                    q.push({i,j});
                    visited[i][j]=true;
                }
            }
        }
        while(!q.empty()){
            int sz=q.size();
            while(sz--){
                pair<int,int>p=q.front();
                int x=p.first;
                int y=p.second;
                q.pop();
                for(auto &dir:directions){
                    int x_=x+dir[0];
                    int y_=y+dir[1];
                    if(x_>=0 && x_<m && y_>=0 && y_<n && visited[x_][y_]==false){
                        q.push({x_,y_});
                        isWater[x_][y_]=isWater[x][y]+1;
                        visited[x_][y_]=true;
                    }
                }
            }
        }
        return isWater;
    }
};