// Ford Fulkerson Algorithm
// 15th Octiber 2023

#include <bits/stdc++.h>
using namespace std;

void init(){
    #ifndef ONLINE_JUDGE
    freopen("st_input.txt", "r", stdin);
    freopen("st_output.txt", "w", stdout);
    freopen("error.txt", "w", stderr);
    #endif
}

class edge{
private:
    int index, end_vertex, capacity;

public:
    edge (int i, int v, int c){
        index = i;
        end_vertex = v;
        capacity = c;
    }

    int get_end_vertex(){
        return this->end_vertex;
    }

    int residual_flow(int flow){
        return (this->capacity - flow);
    }
};

class node{
private: 
    int index;
    bool visit_status;

public:
    int flow;
    node (int idx){
        index = idx;
        visit_status = 0;
    }
    void visit_node(){
        this->visit_status = 1;
    }
    void unvisit_node(){
        this->visit_status = 0;
    }
    bool is_visited(){
        return this->visit_status;
    }
    int get_index(){
        return this->index;
    }
};

int dfs(int x, int delta, vector<vector<edge>> &edges, vector<node> &nodes, vector<vector<int>> &flows, int sink){
    if(nodes[x].is_visited()) return 0;
    nodes[x].visit_node();
    if(nodes[x].get_index()==sink) return delta;
    for(auto y: edges[nodes[x].get_index()]){
        if(y.residual_flow(flows[x][y.get_end_vertex()])==0) continue;
        int del = dfs(y.get_end_vertex(), min(delta, y.residual_flow(flows[x][y.get_end_vertex()])), edges, nodes, flows, sink);
        if(del>0){
            flows[x][y.get_end_vertex()]+=del;
            flows[y.get_end_vertex()][x]-=del;
            return del;
        }
    }
    return 0;
}

void print_matrix(vector<vector<int>> v, int n){
    for(int i=1; i<n+1; i++){
        for(int j=1; j<n+1; j++){
            cout<<v[i][j]<<" ";
        }
        cout<<endl;
    }
    cout<<endl;
}

void solve(){
    int n, m; cin>>n>>m;
    vector<vector<edge>> edges(n+1);
    vector<node> nodes(1,node(0));
    vector<pair<int,int>> dir_edges;
    vector<vector<int>> flows(n+1, vector<int> (n+1));
    for(int i=0; i<n+1; i++) for(int j=0; j<n+1; j++) flows[i][j]=0;
    for(int i=0; i<n; i++) nodes.push_back(node(i+1));
    for(int i=0; i<m; i++){
       int u,v,c;
       cin>>u>>v>>c;
       edges[u].push_back(edge(u,v,c));
       edges[v].push_back(edge(v,u,0));
       dir_edges.push_back({u,v});
    }
    int cur_flow = dfs(1,1e9,edges,nodes,flows,n);
    int total_flow = 0;
    while(cur_flow){
        total_flow += cur_flow;
        for(int i=0; i<n+1; i++) nodes[i].unvisit_node();
        // print_matrix(flows,n);
        cur_flow = dfs(1,1e9,edges,nodes,flows,n);
    }
    // print_matrix(flows,n);

    // cout<<endl;
    // for(auto x: dir_edges){
    //     int u = x.first, v= x.second;
    //     cout<<u<<" "<<v<<" "<<flows[u][v]<<endl;
    // }
    cout<<"Maximum flow is "<<total_flow<<'\n';
}

int main(){
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);
    init();

    auto start = std::chrono::high_resolution_clock::now();
  
    solve();

    auto end = std::chrono::high_resolution_clock::now();
    auto duration = std::chrono::duration_cast<std::chrono::milliseconds>(end - start).count();
    std::cout << "Execution time: " << duration << " ms" << std::endl;
    std::cout << "Ford_Fulkerson" << std::endl;

    return 0;
}