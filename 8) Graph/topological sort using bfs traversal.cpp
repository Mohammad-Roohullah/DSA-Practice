#include <iostream>
#include <vector>
#include <queue>

using namespace std;

// directed graph
class Graph{
	
	public:
    
	int vertices;  
	int edges;
    vector< vector <int> > adjList;  
    vector< vector <int> > adjMatrix;  

    Graph(int v, int e){
        vertices = v;
        edges = e;
        adjList.resize(v);
        adjMatrix.resize(v, vector<int>(v, 0));  // Initialize all edges as 0 (no edge)
    }

    void addEdgeAdjList(int u, int v){
        adjList[u].push_back(v);  
    }

    void addEdgeAdjMatrix(int u, int v){
        adjMatrix[u][v] = 1; 
    }
    
    void create_graph(){
    	
    	int u,v;
    	
		for(int i = 0; i < edges; i++){
	        cout << "Enter edge " << (i + 1) << " (u v): ";
	        cin >> u >> v;
	
	        // Validate that u and v are valid vertices
	        if(u < 0 || u >= vertices || v < 0 || v >= vertices){
	            cout << "Invalid vertices! Please enter vertices between 0 and " << vertices - 1 << endl;
	            i--; // Retry the same edge input
	        } 
			else{
	            addEdgeAdjList(u, v);
	            addEdgeAdjMatrix(u, v);
	        }
	    }
	    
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
    
    void BFS_sort(){
        vector<int> inDegree(vertices, 0);
        vector<int> topologicalOrder;

        // Calculate in-degrees of all vertices
        for(int i = 0; i < vertices; i++){
            for(int j = 0; j < adjList[i].size(); j++){ 
	            int neighbor = adjList[i][j];
	            inDegree[neighbor]++;
	        }
        }

        // Initialize a queue and enqueue all vertices with in-degree 0
        queue<int> q;
        for (int i = 0; i < vertices; i++){
            if(inDegree[i] == 0){
                q.push(i);
            }
        }

        // Process the queue
        while(!q.empty()){
            int current = q.front();
            q.pop();
            
            topologicalOrder.push_back(current);

            // Decrease the in-degree of neighbors
            for(int j = 0; j < adjList[current].size(); j++){ 
	            int neighbor = adjList[current][j];
	            inDegree[neighbor]--;
               
			    // If in-degree becomes 0, add it to the queue
                if(inDegree[neighbor] == 0){
                    q.push(neighbor);
                }
            }
        }

        // Check if there was a cycle
        if(topologicalOrder.size() != vertices){
            cout << "The graph has a cycle, topological sort is not possible." << endl;
        }
		else{
            cout << "\nTopological sort using BFS (Kahn's Algorithm): ";
            for(int j = 0; j < topologicalOrder.size(); j++){
			    cout << topologicalOrder[j] << " ";
			}
            cout << endl;
        }
    }

    
};

int main(){

    int n,e;
    
    cout << "Enter no of nodes: ";
    cin >> n;
    cout << "Enter no of edges: ";
    cin >> e;
    
	Graph g(n,e);
    
    cout << endl;
	g.create_graph();

    g.displayAdjList();

    g.displayAdjMatrix();

    g.BFS_sort();

    return 0;
}
