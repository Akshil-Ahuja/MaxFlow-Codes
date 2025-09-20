//
//  main.cpp
//  Railroad Flow
//
//  Created by Akshil Ahuja on 06/11/24.
//

#include <iostream>
#include <vector>
#include <queue>
#include <map>
#include <set>
using namespace std;

// Time
const int T = 50;
const int INF = 1e9;

// Edge
// Id
// End points (u,v)
// Distance
// IsOccupied <vector>

struct edge{
    static int id;
    int Id, u, v, dist;
    vector<int> IsOccupied;
    
    edge(int startnode, int endnode, int distance){
        Id = id++;
        u = startnode;
        v = endnode;
        dist = distance;
        for(int i=0; i<T; i++){
            IsOccupied.push_back(0);
        }
    }
};

int edge::id = 0;

// Node
// Id
// Max Capacity
// Current Occupation <vector>
// adj list

struct node{
    static int id;
    int Id, MaxCap;
    vector<int> adj_list;
    vector<int> CurFill;
    
    node(int cap){
        Id = id++;
        MaxCap = cap;
        for(int i=0; i<T; i++){
            CurFill.push_back(0);
        }
    }
    
    void addEdge(int EdgeID){
        adj_list.push_back(EdgeID);
    }
};

int node::id = 0;

// Every Big platform has many little platform around it
// this is to incorporate the stopping of trains and get the
// platforms free for other trains

// Every platform has a rail that is not next to a platform

// Y in rails is a platform with 0 capacity

struct train{
    static int id;
    int Id, startNode, endNode, avgSp, startTime;
    vector<int> visNodes;
    
    train (int u, int v, int sp, int t, vector<int> stations){
        Id = id++;
        startNode = u;
        endNode = v;
        avgSp = sp;
        startTime = t;
        visNodes = stations;
    }
};

int train::id = 1;

bool checkEdgeFree(int EdgeId, int starttime, int endtime, vector<edge> &Edges){
    for(int i=starttime; i<endtime; i++){
        if(Edges[EdgeId].IsOccupied[i]) return false;
    }
    return true;
}

void setEdgeOccupied(int EdgeId, int starttime, int endtime, vector<edge> &Edges){
    for(int i=starttime; i<endtime; i++){
        Edges[EdgeId].IsOccupied[i] = 1;
    }
}

// SendTrain
// Apply Simple Dijkstra

int main() {
    // insert code here...
    
    int n, m, t; cin>>n>>m>>t;
    
    vector<node> Nodes;
    vector<edge> Edges;
    
    // Stations
    for(int i=0; i<n; i++){
        int cap; cin>>cap;
        Nodes.push_back(node(cap));
    }
    
    // Edges
    map<pair<int,int>,int> edgeToID;
    for(int i=0; i<m; i++){
        int u,v,d; cin>>u>>v>>d;
        u--; v--;
        Edges.push_back(edge(u,v,d));
        int edgeid = Edges.back().Id;
        Nodes[u].addEdge(edgeid);
        Nodes[v].addEdge(edgeid);
        edgeToID[{u,v}] = edgeid;
        edgeToID[{v,u}] = edgeid;
    }
    
    // Enter Trains in Order of Preference
    
    vector<train> Trains;
    for(int i=0; i<t; i++){
        int u,v,sp,time; cin>>u>>v>>sp>>time;
        u--; v--;
        
        int stps; cin>>stps;
        vector<int> stops(stps);
        for(int j=0; j<stps; j++){
            cin>>stops[j];
            stops[j]--;
        }
        
        // Calculate Path
        
        train rail = train(u,v,sp,time,stops);
        cout<<"Train: "<<rail.Id<<"\n";
        
        if(Nodes[rail.startNode].CurFill[time] == Nodes[rail.startNode].MaxCap){
            cout<<"Platform full at time of start\n";
            continue;
        }
        
        
        cout<<"Station: "<<rail.startNode+1<<", Time: "<<time<<'\n';
        
        int curTime = time;
        set<pair<int, int>> Route;
        
        Nodes[rail.startNode].CurFill[time]++;
        
        for(int j=0; j<stps-1; j++){
            
            priority_queue<pair<int,array<int,3>>, vector<pair<int,array<int,3>>>, greater<pair<int,array<int,3>>>> pq;
            pq.push({curTime,{stops[j], stops[j], curTime}});
            // time, u, v, prevtime
            // update curTime at end
            
            vector<vector<int>> minTimes(Nodes.size(), vector<int>(T,INF));
            map<pair<int,int>,pair<int,int>> childPar;
            
            while(pq.size()){
                node cur = Nodes[pq.top().second[1]];
                int parId = pq.top().second[0];
                int parTime = pq.top().second[2];
                int temptime = pq.top().first;
                pq.pop();
                
//                cout<<cur.Id<<" "<<temptime<<'\n';

                if(temptime >= minTimes[cur.Id][temptime]) continue;
                
                childPar[{cur.Id, temptime}] = {parId,parTime};
                minTimes[cur.Id][temptime] = temptime;
//                cout<<cur.Id<<" "<<childPar[cur.Id]<<'\n';
                
                if(cur.Id == stops[j+1]){
                    curTime = temptime;
                    break;
                }
                
                for(int nexEdge: cur.adj_list){
                    int nex = (Edges[nexEdge].u==cur.Id ? Edges[nexEdge].v : Edges[nexEdge].u);
                    int newtime = temptime + Edges[nexEdge].dist/rail.avgSp;
                    
                    pq.push({ temptime + 1 , {cur.Id , cur.Id, temptime}});
                    if(Nodes[nex].CurFill[newtime % T] != Nodes[nex].MaxCap && checkEdgeFree(nexEdge, temptime, newtime, Edges)){
                        pq.push({ newtime , {cur.Id, nex, temptime}});
                    }
                }
            }
            
            pair<int,int> cur = {stops[j+1],curTime};
            vector<pair<int,int>> tempRoute;
            
            while(cur != childPar[cur]){
                Route.insert({minTimes[cur.first][cur.second], cur.first});
                tempRoute.push_back(cur);
//                cout<<cur.first<<" "<<cur.second<<"\n";
                cur = childPar[cur];
            }
            tempRoute.push_back(cur);
            
//            cout<<"check1\n";
            
            if(tempRoute[0].second==1e9) {
                cout<<"Route Not Possible"<<"\n";
                break;
            }
            
            // update station capacities
            
//            for(auto x: tempRoute) cout<<x.first<<" "<<x.second<<"\n";
//            cout<<'\n';

            for(int k=0; k<tempRoute.size()-1; k++){
                Nodes[tempRoute[k].first].CurFill[tempRoute[k].second]++;
//                cout<<tempRoute[k].first<<" "<<tempRoute[k+1].first<<" "<<edgeToID[{tempRoute[k].first, tempRoute[k+1].second}]<<'\n';
                if(tempRoute[k].first != tempRoute[k+1].first) setEdgeOccupied(edgeToID[{tempRoute[k].first, tempRoute[k+1].first}], tempRoute[k+1].second, tempRoute[k].second, Edges);
            }
            
        }
        
        for(auto x: Route){
            cout<<"Station: "<<x.second+1<<", Time: "<<x.first<<'\n';
        }
        
        for(auto x: Edges){
            cout<<"Edge "<<x.Id+1<<": ";
            for(auto y: x.IsOccupied){
                cout<<y<<" ";
            }
            cout<<'\n';
        }
        for(auto x: Nodes){
            cout<<"Node "<<x.Id+1<<": ";
            for(auto y: x.CurFill){
                cout<<y<<" ";
            }
            cout<<'\n';
        }
        
//        Trains.push_back(train(u,v,sp,time,stops));
    }
    
    // AddTrain Idea
    // Intake Starting, Ending platforms, avg speed, time of start, platforms to stop at in order
    // If at time of start, platform is full, Return -1 as time of reach
    // apply dijkstra and find min time to reach next platform in path
    // time from one platofrm to other is dist/speed
    
    return 0;
}
