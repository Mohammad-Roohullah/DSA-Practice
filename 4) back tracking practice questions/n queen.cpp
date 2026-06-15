#include <iostream>
#include <vector>

using namespace std;

void add_ans(int n, vector < vector<int> > &answer, vector < vector<int> > &board){
	
	vector <int> temp;
	
	for(int i=0; i<n; i++){
		for(int j=0; j<n; j++){
			temp.push_back(board[i][j]);
		}
	}
	answer.push_back(temp);
}

bool safe(int row, int col, int n, vector< vector<int> > &board){
    
    // check in row
    
    int x = row, y = col;
	
	while(y>=0){
		if(board[x][y] == 1){
			return false;
		}
		y--;	
	}
	
	// check in diagonal left
	
	x = row, y = col;

	while(x>=0 && y>=0){
		
		if(board[x][y] == 1){
			return false;
		}
		
		x--;
		y--;
	}
	
	// check in diagonal right
	
	x = row, y = col;

	while(x<n && y>=0){
		
		if(board[x][y] == 1){
			return false;
		}
		
		x++;
		y--;
	}
	
	return true;
	
}

void solve(int col, int n, vector < vector<int> > &answer, vector < vector<int> > &board){
    
    // base case
	if(col == n){
		add_ans(n, answer, board);
		return;
	}
	
	for(int row=0; row<n; row++){
		
		if(safe(row, col, n, board)){
			
			board[row][col] = 1;
			
			solve(col+1, n, answer, board);
			
			board[row][col] = 0;
			
		}
	}
}

vector < vector<int> > n_queen(int n){
    
	vector < vector<int> > answer;
    
	vector < vector<int> > board(n, vector<int>(n, 0));
    
	solve(0, n, answer, board);
	
    cout << "All possible solutions for " << n << "-Queens:\n";
    for (int k = 0; k < answer.size(); k++) {
        for (int i = 0; i < n; i++) {
            for (int j = 0; j < n; j++) {
                cout << answer[k][i * n + j]<< " ";
            }
            cout << endl;
        }
        cout << endl;
    }


}

int main() {
    int n = 4;

    n_queen(n);

    return 0;
}

