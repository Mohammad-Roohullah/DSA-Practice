#include <iostream>
#include <vector>

using namespace std;

bool safe(int row, int col, int value, vector < vector <int> > &board){
	
	for(int i=0; i<board.size(); i++){
		
		if(board[i][col] == value){
			return false;
		}
		
		if(board[row][i] == value){
			return false;
		}
		
		if(board[3*(row/3) + i/3][3*(col/3) + i%3] == value){
			return 	false;
		}
		
	}
	
	return true;
		
}

bool solveSudoku(vector < vector <int> > &board){
	
	int n = board[0].size();
	
	for(int row=0 ; row<n; row++){
		for(int col=0 ; col<n; col++){
			
			if(board[row][col] == 0){ 	// empty cell 
				
				for(int value=1; value<=9; value++){
					
					if(safe(row, col, value, board)){
						
						board[row][col] = value;
						
						bool aageSolPossible = solveSudoku(board);
						
						if(aageSolPossible){
							return true;
						}
						else{
							board[row][col] = 0;
						}
						
					}
					
				}
				return false;
			}
		}
	}
	
	return true;
	
}

void printBoard(vector < vector <int> > &board){
    
	for (int row = 0; row < board.size(); row++){
        for (int col = 0; col < board[0].size(); col++){
            cout << board[row][col] << " ";
        }
        cout << endl;
    }

}

int main(){
	
	int board[9][9] = {
        {5, 3, 0, 0, 7, 0, 0, 0, 0},
        {6, 0, 0, 1, 9, 5, 0, 0, 0},
        {0, 9, 8, 0, 0, 0, 0, 6, 0},
        {8, 0, 0, 0, 6, 0, 0, 0, 3},
        {4, 0, 0, 8, 0, 3, 0, 0, 1},
        {7, 0, 0, 0, 2, 0, 0, 0, 6},
        {0, 6, 0, 0, 0, 0, 2, 8, 0},
        {0, 0, 0, 4, 1, 9, 0, 0, 5},
        {0, 0, 0, 0, 8, 0, 0, 7, 9}
    };
	
	vector < vector <int> > sudoku(9, vector <int>(9));
	
	for(int i = 0; i < 9; i++){
        for(int j = 0; j < 9; j++){
            sudoku[i][j] = board[i][j];
        }
    }
	
	 

    if (solveSudoku(sudoku)) {
        cout << "Sudoku solved successfully!\n\n";
        printBoard(sudoku);
    } else {
        cout << "No solution exists for the given Sudoku.\n";
    }
	
	return 0;
}
