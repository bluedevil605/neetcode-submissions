class Solution {
public:
    class Graph{
        public:
        int V;
        int Wt;
        Graph(int a, int b){
            this->V = a;
            this->Wt = b;
        }
    };
    int dij(vector<vector<Graph>>& g, int src, int n){
        vector<int> dist(n+1, INT_MAX);
        priority_queue<pair<int,int>,
        vector<pair<int,int>>,
        greater<pair<int,int>>> pq;
        dist[src] = 0;
        pq.push({0 , src});
        while(!pq.empty()){
            auto [d, u] = pq.top();
            pq.pop();
            if(d > dist[u]) continue;
            for(Graph e : g[u]){
                if(dist[e.V] > dist[u] + e.Wt){
                    dist[e.V] = dist[u] + e.Wt;
                    pq.push({dist[e.V],e.V});
                }
            }
        }
        int ans = 0;
        for(int i = 1; i <=n; i++){
            if(dist[i] == INT_MAX){
                return -1;
            }
            ans = max(ans, dist[i]);
        }
        return ans;
    }
    int networkDelayTime(vector<vector<int>>& times, int n, int k) {
        vector<vector<Graph>> g(n+1);
        for(int i = 0; i < times.size(); i++){
            g[times[i][0]].push_back(Graph(times[i][1],times[i][2]));
        }
        return dij(g,k,n);
    }
};
