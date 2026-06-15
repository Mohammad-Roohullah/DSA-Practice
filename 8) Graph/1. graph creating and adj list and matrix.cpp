#include <iostream>
#include <vector>
using namespace std;

// undirected graph
class Graph{
	
	public:
    
	int vertices;  
    vector< vector <int> > adjList;  
    vector< vector <int> > adjMatrix;  

    Graph(int V){
        vertices = V;
        adjList.resize(V);
        adjMatrix.resize(V, vector<int>(V, 0));  // Initialize all edges as 0 (no edge)
    }

    void addEdgeAdjList(int u, int v){
        adjList[u].push_back(v);  
        adjList[v].push_back(u);  
    }

    void addEdgeAdjMatrix(int u, int v){
        adjMatrix[u][v] = 1; 
        adjMatrix[v][u] = 1;  
    }

    void displayAdjList(){
       
	    cout << "\nAdjacency List:" << endl;
       
	    for(int i = 0; i < vertices; i++){
            cout << "Vertex " << i << ": ";
            for(int j = 0; j < adjList[i].size(); j++){
                cout << adjList[i][j] << " ";
            }
            cout << endl;
        }
    }

    void displayAdjMatrix(){
       
	    cout << "\nAdjacency Matrix:" << endl;
       
	    for(int i = 0; i < vertices; i++){
            for(int j = 0; j < vertices; j++){
                cout << adjMatrix[i][j] << " ";
            }
            cout << endl;
        }
    }
};

int main(){

    int n,e,u,v;
    
    cout << "Enter no of nodes: ";
    cin >> n;
    cout << "Enter no of edges: ";
    cin >> e;
    
	Graph g(n);
    
    cout << endl;
    for(int i = 0; i < e; i++){
        cout << "Enter edge " << (i + 1) << " (u v): ";
        cin >> u >> v;

        // Validate that u and v are valid vertices
        if(u < 0 || u >= n || v < 0 || v >= n){
            cout << "Invalid vertices! Please enter vertices between 0 and " << n - 1 << endl;
            i--; // Retry the same edge input
        } 
		else{
            g.addEdgeAdjList(u, v);
            g.addEdgeAdjMatrix(u, v);
        }
    }

    g.displayAdjList();

    g.displayAdjMatrix();

    return 0;
}

