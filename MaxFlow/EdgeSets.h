//
//  EdgeSets.h
//  MaxFlow
//
//  Created by Akshil Ahuja on 11/07/24.
//

#ifndef EdgeSets_h
#define EdgeSets_h

#include <iostream>
#include <vector>
using namespace std;

struct item{
    int val;
    int siz;
};

struct edgeSets{
    int sized;
    vector<item> values;
    item NEUTRAL_VALUE = {0,0};

    item merge(item a, item b) {
        return {0, a.siz + b.siz};
    }

    item single(int a){
        return {a, 1};
    }

    void init(int n) {
        sized = 1;
        while(sized < n) sized*=2;
        values.assign(2*sized, NEUTRAL_VALUE);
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
        build(a, 0, 0, sized);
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
        values[sized - 1 + pos] = single(val);
        merge_going_up((sized-2+pos)/2);
    }

    void prnt(){
        for(int i=0; i<2*sized; i++){
            cout<<values[i].val<<" "<<values[i].siz<<'\n';
        }
    }
};

#endif /* EdgeSets_h */
