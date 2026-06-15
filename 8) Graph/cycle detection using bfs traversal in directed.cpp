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
    
    bool is_cycle_bfs(int vertex, vector<bool>& visited, vector<bool>& inQueue){
        
        queue<int> q;

        visited[vertex] = true;
        inQueue[vertex] = true;
        q.push(vertex);

        
        while(!q.empty()){
            int currentVertex = q.front();
            q.pop();

            for(int i=0; i < adjList[currentVertex].size(); i++){
			    
				int neighbor = adjList[currentVertex][i];
				
				if(inQueue[neighbor]){
                    return true;
                }
				else if(!visited[neighbor]){
				        visited[neighbor] = true;
				        inQueue[neighbor] = true;
				        q.push(neighbor);
			    }
			    else{
			    	return true;
				}
			}
			
			inQueue[currentVertex] = false;

        }
        return false;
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
    
    vector<bool> visited(n, false);
	vector<bool> inQueue(n, false); 
	
    for(int i=0; i<n; i++){
    
		if(!visited[i]){
			
        	if(g.is_cycle_bfs(i, visited, inQueue)){
        		cout << "\ncycle detected\n";
        		return 0;
			}
        }
	
	}
	cout << "\ncycle not detected\n"; 

    return 0;
}
