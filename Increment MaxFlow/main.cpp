//
//  main.cpp
//  Increment MaxFlow
//
//  Created by Akshil Ahuja on 26/08/24.
//

#include <iostream>
#include <vector>
#include <set>
#include <queue>
#include <fstream>
using namespace std;

struct Aug_Path{
    int flow;
    vector<int> path;
};

class FlowNetwork{
private:
    // Residual Graph
    int n;
    vector<vector<int>> adj_mat; // for lookup
    vector<set<pair<int,int>>> adj_list; // for faster traversal
    vector<vector<int>> flow_mat; // for flow
    int MaxFlow;
    bool isMax;
    
    // Function to find augmenting path between s and t
    // with each edge having capacity atleast del
    Aug_Path Find_Aug_Path(int s, int t, int del){
        vector<int> cur_path;
        
        priority_queue<pair<int,int>> pq;
        pq.push({1e9,s});

        vector<pair<int,int>> flow_parent(n);
        // flow_parent[i] = {flow value, parent_index}
        flow_parent[s] = {1e9,s};

        for(int i=0; i<n; i++) {
            flow_parent[i].second= i;
        }

        while(pq.size()!=0){
            auto cur = pq.top();
            pq.pop();

            if(cur.first < flow_parent[cur.second].first) continue;

            auto it = (adj_list[cur.second].end());

            while(true){
                if(it == adj_list[cur.second].begin()) break;
                auto x= *prev(it);

                if(x.first < del) break;
                int next_flow= min(cur.first, x.first);
                if(flow_parent[x.second].first< next_flow) {
                    flow_parent[x.second] = {next_flow, cur.second};
                    pq.push({next_flow, x.second});
                }

                it--;
            }
        }

        int i= t;
        while(flow_parent[i].second!=i){
            cur_path.push_back(i);
            i= flow_parent[i].second;
        }
        cur_path.push_back(i);
        reverse(cur_path.begin(),cur_path.end());
        if(cur_path[0] == s && cur_path.back() == t) return {del, cur_path};
        else return {0,{}};
    }
    
    int Find_Max_Flow(int s, int t){
        int max_cap=0;
        for(int i=0; i<n; i++){
            for(int j=0; j<n; j++){
                max_cap = max(max_cap, adj_mat[i][j]);
            }
        }
        
        int del = 1;
        while(del*2<max_cap) del*=2;
        
        int total_flow = MaxFlow;
        while(del > 0){
            auto aug_path = Find_Aug_Path(s, t, del);
            if(aug_path.path.size()==0) del>>=1;
            else {
                total_flow += aug_path.flow;
                Update_Network(aug_path);
            }
        }
        
        return total_flow;
    }
    
    void Update_Network(Aug_Path A){
        
//        for(auto x: A.path) cout<<x<<" "; cout<<'\n';
        
        for(int i=0; i<A.path.size()-1; i++){
            adj_list[A.path[i]].erase({adj_mat[A.path[i]][A.path[i+1]],A.path[i+1]});
            adj_list[A.path[i+1]].erase({adj_mat[A.path[i+1]][A.path[i]],A.path[i]});
        }
        
        // update adj_mat
        for(int i=0; i<A.path.size()-1; i++){
            adj_mat[A.path[i]][A.path[i+1]] -= A.flow;
            adj_mat[A.path[i+1]][A.path[i]] += A.flow;
        }
        
        for(int i=0; i<A.path.size()-1; i++){
            adj_list[A.path[i]].insert({adj_mat[A.path[i]][A.path[i+1]], A.path[i+1]});
            adj_list[A.path[i+1]].insert({adj_mat[A.path[i+1]][A.path[i]], A.path[i]});
        }
    }
    
    void print_mat(){
        for(int i=0; i<n; i++){
            for(int j=0; j<n; j++){
                cout<<adj_mat[i][j]<<" ";
            }
            cout<<'\n';
        }
        cout<<'\n';
    }
    
public:
    FlowNetwork(int N, vector<array<int,3>> &edges){
        n = N;
        isMax = 0;
        MaxFlow = 0;
        // resize vectors
        adj_mat.resize(n);
        for(int i=0; i<n; i++) adj_mat[i].resize(n);
        adj_list.resize(n);
        flow_mat.resize(n);
        for(int i=0; i<n; i++) flow_mat[i].resize(n);
        
        for(auto edge: edges){
            int u = edge[0];
            int v = edge[1];
            int w = edge[2];
            adj_mat[u][v] = w;
            adj_list[u].insert({w,v});
        }
        
        MaxFlow = Find_Max_Flow(0,n-1);
        isMax = 1;
    }
    
    int GetMaxFlow(){
        if(isMax == 0){
            MaxFlow = Find_Max_Flow(0,n-1);
            isMax = 1;
//            print_mat();
        }
        return MaxFlow;
    }
    
    // AddEdge
    int AddEdge(int u, int v, int w){
        
        if(adj_mat[u][v]==0 && adj_mat[v][u]==0){
            adj_mat[u][v] = w;
            adj_list[u].insert({w,v});
            isMax = 0;
            return 0;
        }
        else{
            return -1;
        }
    }
    
    // AddVertex
    void AddVertex(vector<array<int,3>> newEdges){
        // v, w, dir
        adj_list.push_back({});
        for(int i=0; i<n; i++) adj_mat[i].push_back(0);
        adj_mat.push_back(vector<int> (n+1,0));
        
        for(auto edge: newEdges){
            int v = edge[0];
            int w = edge[1];
            int dir = edge[2];
            
            if(dir == 0) {
                adj_mat[n][v] = w;
                adj_list[n].insert({w,v});
            }
            else {
                adj_mat[v][n] = w;
                adj_list[v].insert({w,n});
            }
        }
        isMax = 0;
        n++;
    }
};

int main() {
    // insert code here...
    
    freopen("input.txt", "r", stdin);
    
    int n,m; cin>>n>>m;
    vector<array<int,3>> edges(m);
    for(int i=0; i<m; i++){
        cin>>edges[i][0]>>edges[i][1]>>edges[i][2];
        edges[i][0]--;
        edges[i][1]--;
    }
    
    cout<<n<<'\n';
    for(auto x: edges){
        cout<<x[0]<<" "<<x[1]<<" "<<x[2]<<'\n';
    }
    return 0;
    
    FlowNetwork* Network = new FlowNetwork(n, edges);
    
    cout<<Network->GetMaxFlow()<<'\n';
    
    Network->AddEdge(0, 5, 50);
    
    cout<<Network->GetMaxFlow()<<'\n';
    
    return 0;
}


// Workflow

// NETWORK CLASS

// Variables
// Store Graph

// Functions
// - Send Flow of f from A to B
// - Send Max possible flow from A to B
// - Find Augmenting path from A to B
// - Update flow on graph
// - Add new edge
