// Random Network Generator
// 2nd April 2024

#include <bits/stdc++.h>
using namespace std;

void init(){
    #ifndef ONLINE_JUDGE
    freopen("st_input.txt", "w", stdout);
    freopen("error.txt", "w", stderr);
    #endif
}

struct item{
    int val;
    int siz;
};

struct edgeSets{
    int size;
    vector<item> values;
    item NEUTRAL_VALUE = {0,0};

    item merge(item a, item b) {
        return {0, a.siz + b.siz};
    }

    item single(int a){
        return {a, 1};
    }

    void init(int n) {
        size=1;
        while(size<n) size*=2;
        values.assign(2*size, NEUTRAL_VALUE);
    }

    void build(vector<int> &a, int x, int lx, int rx) {
        if(rx-lx==1) {
        if(lx < (int)a.size()) {
            values[x] = single(a[lx]);
            }
            return;
        }

        int m= (lx+rx)/2;
        build(a, 2*x+1, lx, m);
        build(a, 2*x+2, m, rx);
        values[x] = merge(values[2*x+1], values[2*x+2]); 
    } 

    void build(vector<int> &a){
        build(a, 0, 0, size);
    }

    void merge_going_up(int idx){

        values[idx] = merge(values[2*idx+1], values[2*idx+2]);

        if(idx == 0) return;

        merge_going_up((idx-1)/2);
    }

    int find_idx(int idx, int cur_idx){
        if(values[cur_idx].val !=0){
            return cur_idx;
        }
        if(values[2*cur_idx+1].siz < idx){
            return find_idx(idx- values[2*cur_idx+1].siz, 2*cur_idx+2);
        } 
        else {
            return find_idx(idx, 2*cur_idx+1);
        }
    }

    int find_val(int idx){
        return values[find_idx(idx, 0)].val;
    }

    void erase(int idx){
        int x= find_idx(idx,0);
        values[x] = NEUTRAL_VALUE;
        merge_going_up((x-1)/2);
    }

    void add(int val, int pos){
        values[size - 1 + pos] = single(val);
        merge_going_up((size-2+pos)/2);
    }

    void prnt(){
        for(int i=0; i<2*size; i++){
            cout<<values[i].val<<" "<<values[i].siz<<'\n';
        }
    }
};

void solve(){

    unsigned seed = std::chrono::system_clock::now().time_since_epoch().count();
    std::mt19937 gen(seed);
    std::uniform_int_distribution<std::mt19937::result_type> dist;

    int n = dist(gen);
    n= 100;
    int flow_cap = 100;
    int k= 5;

    vector<int> a(n);
    iota(a.begin(),a.end(),1);

    int src= 1;
    int snk= n;

    set<int> adj[n+1];

    while(k--){
        edgeSets Unused;
        vector<int> Used;
        Unused.init(n);
        Unused.build(a);

        int unused_size= n-2;

        Used.push_back(src);
        Unused.erase(max(src,snk));
        Unused.erase(min(src,snk));


        for(int i=0; i<n-2; i++){
            int x= dist(gen)% Used.size();
            int y= 1+ dist(gen)% unused_size;

            int val_x = Used[x];
            int val_y = Unused.find_val(y);

            if(adj[val_y].find(val_x)!=adj[val_y].end()) {
                adj[val_y].erase(val_x);
            }
            adj[val_x].insert(val_y);
            // cout<<val_x<<" "<<val_y<<'\n';

            Used.push_back(val_y);
            Unused.erase(y);
            unused_size--;
        }

        int x= dist(gen)% Used.size();
        int val_x = Used[x];
        adj[val_x].insert(snk);
        // cout<<val_x<<" "<<snk<<'\n';
        Used.push_back(snk);
    }

    // for(int i=1; i<n+1; i++){
    //     for(auto x: adj[i]){
    //         cout<<x<<" ";
    //     }
    //     cout<<endl;
    // }

    vector<array<int, 3>> graph;
    for(int i=1; i<n+1; i++){
        for(auto x: adj[i]){
            int cap = dist(gen)%flow_cap + 1;
            graph.push_back({i, x, cap});
        }
    }

    cout<<n<<" "<<graph.size()<<'\n';
    for(auto x: graph){
        cout<<x[0]<<" "<<x[1]<<" "<<x[2]<<'\n';
    }
}

int main(){
  std::ios::sync_with_stdio(false);
  std::cin.tie(nullptr);
  init();

  int t=1;
  while(t--){
    solve();
  }

  return 0;
}