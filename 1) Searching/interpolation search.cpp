#include <iostream>
using namespace std;

void interpolationSearch(int arr[], int n, int x){ 
    int low = 0, high = n-1; 

    while (low <= high && x >= arr[low] && x <= arr[high]){ 
    
        if (low == high){ 
            if (arr[low] == x){
            	cout << "Element " << x << " found at index " << low << endl;
            	return; 
			} 
            else{
            	cout << "Element " << x << " not found in the array." << endl;
            	return;
			}
        } 

        int pos = low + (((high - low) / (arr[high] - arr[low])) * (x - arr[low])); 

        // Condition of target found 
        if (arr[pos] == x){
        	cout << "Element " << x << " found at index " << pos << endl;
        	return; 
		} 
            
        // If x is larger, x is in upper part 
        if (arr[pos] < x){
        	low = pos + 1;
		} 
        // If x is smaller, x is in the lower part 
        else{
        	high = pos - 1; 
		}   
    } 
    cout << "Element " << x << " not found in the array." << endl;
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

    int key = 9;
    
   interpolationSearch(arr, size, key);

    return 0;
}
