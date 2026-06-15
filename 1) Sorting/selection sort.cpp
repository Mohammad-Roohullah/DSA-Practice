#include <iostream>
using namespace std;

void print(int arr[], int n){
	for(int i=0; i<n; i++){
		cout << arr[i] << " ";
	}
	cout << endl;
}

int main(){

	int arr[] = { 64, 34, 25, 12, 22, 11, 90 };
	int n = 7;
	
	cout << "Before selection sort:\n";
	print(arr,n);

	for(int i=0; i<n; i++){
		
		int min = i;
		for(int j=min+1; j<n; j++){
			
			if(arr[j] < arr[min]){
				min = j;
			}
		}
		int temp = arr[i];
		arr[i] = arr[min];
		arr[min] = temp; 
		 
	}
	
	cout << "\nAfter selection sort:\n";
	print(arr,n);
	
	return 0;
}
