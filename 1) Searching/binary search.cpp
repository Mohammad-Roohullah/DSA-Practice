#include <iostream>
using namespace std;

void binary_search_arr(int arr[], int size, int key){
	
	int start = 0, end = size;
	
	while(start<=end){
		int mid = start + (end-start)/2;
		
		if(arr[mid] == key){
			cout << "Element " << key << " found at index " << mid << endl;
            return;
		}
		else if(arr[mid] < key){
			start = mid+1;
		}
		else{
			end = mid-1;
		}
	}
	cout << "Element " << key << " not found in the array." << endl;
}

void print(int arr[], int size){
	for (int i = 0; i < size; ++i) {
        cout << arr[i] << " ";
    }
    cout << endl;
}

int main(){
	
    int arr[] = {1, 3, 5, 7, 9, 11, 13};
    int size = sizeof(arr) / sizeof(arr[0]);

    cout << "Array: ";
    
    print(arr,size);

    int key = 5;
    
   binary_search_arr(arr, size, key);

    return 0;
}
