// Push Relabel Algorithm
// 18th October 2023

#include <bits/stdc++.h> 
using namespace std; 

void init(){
    #ifndef ONLINE_JUDGE
    freopen("st_input.txt", "r", stdin);
    freopen("st_output.txt", "w", stdout);
    freopen("error.txt", "w", stderr);
    #endif
}

// Initializing Edge Struct
struct Edge{ 
    int flow, capacity, u, v; 
    Edge(int flow, int capacity, int u, int v){ 
        this->flow = flow; 
        this->capacity = capacity; 
        this->u = u; 
        this->v = v; 
    } 
}; 

// Initializing Vertex Struct
struct Vertex{ 
    int h, e_flow; 
    Vertex(int h, int e_flow){ 
        this->h = h; 
        this->e_flow = e_flow; 
    } 
}; 

// Graph strcture
class Graph{ 
    // Variables required
    int V;
    vector<Vertex> ver; 
    vector<Edge> edge; 

    bool push(int u); 

    void relabel(int u); 

    void preflow(int s); 

    void updateReverseEdgeFlow(int i, int flow); 

public: 
    Graph(int V);

    void addEdge(int u, int v, int w); 

    int getMaxFlow(int s, int t); 
}; 

// Constructor
// O(V)
Graph::Graph(int V){ 
    this->V = V; 

    for (int i = 0; i < V; i++) 
        ver.push_back(Vertex(0, 0)); 
} 

// Function to add edges to the Graph
// O(1)
void Graph::addEdge(int u, int v, int capacity){ 
    edge.push_back(Edge(0, capacity, u, v)); 
} 

// Defining Pre-Flow for initialization
// O(E)
void Graph::preflow(int s){ 
    ver[s].h = ver.size(); 

    for (int i=0; i<edge.size(); i++){ 
        if (edge[i].u == s){ 
            edge[i].flow = edge[i].capacity; 
            ver[edge[i].v].e_flow += edge[i].flow; 
            edge.push_back(Edge(-edge[i].flow, 0, edge[i].v, s)); 
        } 
    } 
} 

// Find overflow Vertex
// O(V)
int overFlowVertex(vector<Vertex>& ver){ 
    for (int i = 1; i < ver.size() - 1; i++) 
        if (ver[i].e_flow > 0) 
            return i; 
    return -1; 
} 

// Updated residual edge
// O(E)
void Graph::updateReverseEdgeFlow(int i, int flow){ 
    int u = edge[i].v, v = edge[i].u; 

    for (int j=0; j<edge.size(); j++){ 
        if (edge[j].v == v && edge[j].u == u){ 
            edge[j].flow -= flow; 
            return; 
        } 
    } 

    Edge e = Edge(0, flow, u, v); 
    edge.push_back(e); 
} 

// Pushes Excess flow out of vertex
// O(E*V)
bool Graph::push(int u){ 
    for (int i = 0; i < edge.size(); i++){ 
        if (edge[i].u == u) { 
            if (edge[i].flow == edge[i].capacity) continue; 

            if (ver[u].h > ver[edge[i].v].h){ 
                int flow = min(edge[i].capacity - edge[i].flow, ver[u].e_flow); 

                ver[u].e_flow -= flow; 
                ver[edge[i].v].e_flow += flow; 
                edge[i].flow += flow; 

                updateReverseEdgeFlow(i, flow); 
                return true; 
            } 
        } 
    } 
    return false; 
} 

// Increases height of vertices
// O(E)
void Graph::relabel(int u){ 
    int mh = INT_MAX; 

    for (int i = 0; i < edge.size(); i++){ 
        if (edge[i].u == u){ 
            if (edge[i].flow == edge[i].capacity) continue; 

            if (ver[edge[i].v].h < mh) { 
                mh = ver[edge[i].v].h; 
                ver[u].h = mh + 1; 
            } 
        } 
    } 
} 

// Pre-Flow Driver
int Graph::getMaxFlow(int s, int t){ 
    preflow(s); // O(E)
    
    while (overFlowVertex(ver) != -1){
        int u = overFlowVertex(ver);
        if (!push(u)) relabel(u);
    } 

    return ver.back().e_flow; 
} 

int main(){ 
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);
    init();

    auto start = std::chrono::high_resolution_clock::now();

    int n,m; cin>>n>>m;
    Graph g(n); 
    for(int i=0; i<m; i++){
        int u,v,w;
        cin>>u>>v>>w; u--,v--;
        g.addEdge(u,v,w);
    }

    int s = 0, t = n-1; 

    cout<<"Maximum flow is "<<g.getMaxFlow(s, t)<<'\n';

    auto end = std::chrono::high_resolution_clock::now();
    auto duration = std::chrono::duration_cast<std::chrono::milliseconds>(end - start).count();
    std::cout << "Execution time: " << duration << " ms" << std::endl;
    std::cout << "Push_Relabel" << std::endl;
    return 0; 
}


/*
Test Case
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
