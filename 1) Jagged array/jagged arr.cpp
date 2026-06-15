#include<iostream>
#include<string>

using namespace std;

int main(){
	
	int row_size;
	
	cout << "Enter row size: ";
	cin >> row_size;
	cout << endl;
	
	int col_size[row_size];
	
	int **arr = new int*[row_size];
	
	for(int i = 0; i < row_size; i++){
		cout << "Enter column size: ";
		cin >> col_size[i];
		arr[i] = new int[col_size[i]];
		for(int j = 0; j < col_size[i]; j++){
			arr[i][j] = j+1;
		}
	}
	
	cout << endl;
	for(int i = 0; i < row_size; i++){
		for(int j = 0; j < col_size[i]; j++){
			cout << arr[i][j] << " ";
		}
		cout << endl;
	}
	
	delete[] arr;
	
	return 0;
}
