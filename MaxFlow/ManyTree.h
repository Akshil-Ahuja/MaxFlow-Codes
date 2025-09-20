//
//  ManyTree.h
//  MaxFlow
//
//  Created by Akshil Ahuja on 11/07/24.
//

#ifndef ManyTree_h
#define ManyTree_h

#include <iostream>
#include <vector>
#include <set>
#include <array>
#include <chrono>
#include <random>
#include <thread>
#include <functional>
#include <mutex>
#include "EdgeSets.h"
using namespace std;

class NetworkGen {
    int n;
    int k;
    int flow_cap;
    int src;
    int snk;
    vector<int> a;
    vector<set<int>> adj;
    mutex setmutexes;
    
public:
    NetworkGen(int N, int K, int Flow_val, int Src, int Snk){
        this->n = N;
        this->k = K;
        this->flow_cap = Flow_val;
        this->src = Src;
        this->snk = Snk;
        a.resize(n);
        adj.resize(n+1);
        iota(a.begin(),a.end(),1);
    }
    
    NetworkGen(int N, int K, int Flow_val){
        this->n = N;
        this->k = K;
        this->flow_cap = Flow_val;
        this->src = 1;
        this->snk = N;
        a.resize(n);
        adj.resize(n+1);
        iota(a.begin(),a.end(),1);
    }
    
    void add_to_set(int set_id, int data){
        scoped_lock lock(setmutexes);
        adj[set_id].insert(data);
    }
    
    void remove_from_set(int set_id, int data){
        scoped_lock lock(setmutexes);
        adj[set_id].erase(data);
    }
    
    void MakeSpanningTree(){
        unsigned seed = std::chrono::system_clock::now().time_since_epoch().count();
        std::mt19937 gen(seed);
        std::uniform_int_distribution<std::mt19937::result_type> dist;
        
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

//            if(adj[val_y].find(val_x)!=adj[val_y].end()) {
//                adj[val_y].erase(val_x);
//            }
            remove_from_set(val_y, val_x);
//            adj[val_x].insert(val_y);
            add_to_set(val_x, val_y);
//             cout<<val_x<<" "<<val_y<<'\n';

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
    
    void generate(){
        unsigned seed = std::chrono::system_clock::now().time_since_epoch().count();
        std::mt19937 gen(seed);
        std::uniform_int_distribution<std::mt19937::result_type> dist;
        
        vector<thread> vct_thr;

        // Create and start threads
        for (int i = 0; i < k; i++) {
            thread th1(&NetworkGen::MakeSpanningTree, this);
            vct_thr.push_back(std::move(th1));
        }

        // Join threads
        for (auto& thr : vct_thr) {
            if (thr.joinable()) {
                thr.join();
            }
        }
        
//        for (int i=0; i<k; i++) {
//            MakeSpanningTree();
//        }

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

//        cout<<n<<" "<<graph.size()<<'\n';
//        for(auto x: graph){
//            cout<<x[0]<<" "<<x[1]<<" "<<x[2]<<'\n';
//        }
    }
};


#endif /* ManyTree_h */
