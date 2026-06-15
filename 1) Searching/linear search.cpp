#include <iostream>
using namespace std;

// using linked list

//void linear_search_ll(Node* &head, int key){
//	Node* current = head;
//	int i=1;
//    while (current != NULL){
//        if (current->data == key){
//        	cout << "Element " << key << " found at index " << i << endl;
//            return; 
//        }
//        i++;
//        current = current->next;
//    }
//    cout << "Element " << key << " not found in the array." << endl; 
//}

void linear_search_arr(int arr[], int size, int key){
    for (int i = 0; i < size; ++i) {
        if (arr[i] == key) 
        {
            cout << "Element " << key << " found at index " << i << endl;
            return;
        }
    }
    cout << "Element " << key << " not found in the array." << endl;
}

int main() {
	
    int arr[] = {1, 3, 5, 7, 9, 11, 13};
    int size = sizeof(arr) / sizeof(arr[0]);

    cout << "Array: ";
    
    for (int i = 0; i < size; ++i) {
        cout << arr[i] << " ";
    }
    cout << endl;

    int key = 11;
    
   linear_search_arr(arr, size, key);

    return 0;
}
