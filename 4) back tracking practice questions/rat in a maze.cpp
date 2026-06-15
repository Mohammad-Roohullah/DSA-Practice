#include <iostream>
#include <vector>

using namespace std;

bool safe(int x, int y, vector< vector<int> > &arr, int n, vector< vector<bool> > &visited){
    return (x >= 0 && x < n && y >= 0 && y < n && visited[x][y] != 1 && arr[x][y] == 1);
}

void solve(int x, int y, vector< vector<int> > &arr, int n, vector<string> &every_path, vector< vector<bool> > &visited, string path){
    
    // base case
	if(x == n - 1 && y == n - 1){
        every_path.push_back(path);
        return;
    }

    visited[x][y] = 1;

	// up down left right
    if(safe(x+1, y, arr, n, visited)){
        solve(x+1, y, arr, n, every_path, visited, path + "D ");
    }
    
    if(safe(x-1, y, arr, n, visited)){
        solve(x-1, y, arr, n, every_path, visited, path + "U ");
    }
    
    if(safe(x, y-1, arr, n, visited)){
        solve(x, y-1, arr, n, every_path, visited, path + "L ");
    }
    
    if(safe(x, y+1, arr, n, visited)){
        solve(x, y+1, arr, n, every_path, visited, path + "R ");
    }

    visited[x][y] = 0;
}

vector<string> rat_in_a_maze(vector< vector<int> > &arr, int n){
    
	vector<string> every_path;
    
	vector< vector<bool> > visited(n, vector<bool>(n, 0));
    
	string path = "";
    
	solve(0, 0, arr, n, every_path, visited, path);
	
    cout << "All possible paths to solve the maze:\n";
    for(int i = 0; i < every_path.size(); i++){
        cout << every_path[i] << endl;
    }

    //return every_path;
}

int main(){
    int n = 5;

    int arr2D[5][5] = {
        {1, 0, 0, 0, 0},
        {1, 1, 1, 0, 0},
        {1, 1, 0, 1, 0},
        {1, 1, 1, 1, 0},
        {0, 0, 0, 1, 1}
    };

    // Convert the 2D array to vector<vector<int>>
    vector< vector<int> > arr(n, vector<int>(n));
    for(int i = 0; i < n; i++){
        for(int j = 0; j < n; j++){
            arr[i][j] = arr2D[i][j];
        }
    }

    rat_in_a_maze(arr, n);

    return 0;
}

