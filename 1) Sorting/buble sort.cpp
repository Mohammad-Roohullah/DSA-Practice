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
	
	cout << "Before bubble sort:\n";
	print(arr,n);
	
	cout << "\nBubble sorting:\n";
	for(int i=0; i<n-1; i++){
		
		bool swap = false;
		
		for(int j=0; j<n-i-1; j++){
			if(arr[j] > arr[j+1]){
				int temp = arr[j];
				arr[j] = arr[j+1];
				arr[j+1] = temp;
				swap = true;
				print(arr,n);
			}
		}
		if(!swap){
			break;
		}
	}
	
	cout << "\nAfter bubble sort:\n";
	print(arr,n);
	
	return 0;
}
