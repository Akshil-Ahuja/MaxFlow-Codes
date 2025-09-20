// Capacity Scaling Algorithm
// 5th March 2024

#include <bits/stdc++.h>
using namespace std;

void init(){
    #ifndef ONLINE_JUDGE
    freopen("st_input.txt", "r", stdin);
    freopen("st_output.txt", "w", stdout);
    freopen("error.txt", "w", stderr);
    #endif
}

int max_aug(int s, int t, int delta, int n, vector<set<pair<int,int>>> &w_adj, vector<int> &cur_path){

    priority_queue<pair<int,int>> pq;
    pq.push({1e9,0});

    vector<pair<int,int>> flow_parent(n);
    // flow_parent[i] = {flow value, parent_index}
    flow_parent[0]= {1e9,0};

    for(int i=0; i<n; i++) {
        flow_parent[i].second= i;
    }

    while(pq.size()!=0){
        auto cur = pq.top();
        pq.pop();

        if(cur.first < flow_parent[cur.second].first) continue;

        auto it = (w_adj[cur.second].end());

        while(true){
            if(it == w_adj[cur.second].begin()) break;
            auto x= *prev(it);

            if(x.first < delta) break;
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
    reverse(cur_path.begin(),cur_path.end());

    // for(int i=0; i<n; i++){
    //     cout<<flow_parent[i].first<<" "<<flow_parent[i].second<<'\n';
    // }

    return flow_parent[t].first;
}

void update_network(int max_path, int s, vector<set<pair<int,int>>> &adj, vector<set<pair<int,int>>> &w_adj, vector<int> &cur_path){
    int cur= s;
    for(int i=0; i<cur_path.size(); i++){

        int u = cur;
        int v = cur_path[i];

        auto forward_edge = (adj[u].upper_bound({v,-1}));
        auto backward_edge =  (adj[v].upper_bound({u, -1}));

        int W_u_to_v = (*forward_edge).second;
        int W_v_to_u = (*backward_edge).second;

        adj[u].erase(forward_edge);
        adj[v].erase(backward_edge);
        adj[u].insert({v, W_u_to_v - max_path});
        adj[v].insert({u, W_v_to_u + max_path});

        w_adj[u].erase({W_u_to_v, v});
        w_adj[v].erase({W_v_to_u, u});
        w_adj[u].insert({W_u_to_v - max_path, v});
        w_adj[v].insert({W_v_to_u + max_path, u});

        cur= cur_path[i];
    }
}

void solve(){
    int n, m; cin>>n>>m;
    vector<set<pair<int,int>>> adj(n); 
    vector<set<pair<int,int>>> w_adj(n);
    vector<int> cur_path;
    int max_edge = 0;
    for(int i= 0; i<m; i++) {
        int u,v,w; cin>>u>>v>>w;
        u--, v--;
        max_edge = max(max_edge, w);
        adj[u].insert({v,w}), adj[v].insert({u,0});
        w_adj[u].insert({w,v}), w_adj[v].insert({0,u});
    }

    int delta= pow(2,floor(log2(max_edge)));

    int max_path=0;

    int max_flow = 0;

    while(delta>0){
        cur_path.clear();
        max_path = max_aug(0, n-1, delta, n, w_adj, cur_path);
        // cout<<max_path;
        // cout<<"\n\n";

        if(max_path == 0){
            delta>>=1;
        }
        else{
            max_flow+= max_path;
            update_network(max_path, 0, adj, w_adj, cur_path);
        }
    }
    cout<<max_flow<<'\n';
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
    std::cout << "Capacity Scaling" << std::endl;

    return 0;
}

/*
6 9
1 2 16
1 3 13
3 2 4
2 4 12
3 5 14
5 4 7
4 3 9
4 6 20
5 6 4
*/