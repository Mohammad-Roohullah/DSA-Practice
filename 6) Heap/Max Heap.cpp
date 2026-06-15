#include<iostream>
using namespace std;

class Max_Heap{
	
	public:
		
	int* arr;
	int capacity;
	int size;
	
	Max_Heap(int c){
		capacity = c;
		size = 0;
		arr = new int[c+1];
	}
	
	void insert_max_heap(int v){
		
		if(size == capacity){
			cout << "array is full\n";
			return;
		}
		
		arr[++size] = v;
		
		int index = size;
		while(index != 0 && arr[index] > arr[index / 2]){
			swap(arr[index], arr[index / 2]);
            index = index / 2;
			
		}
		
	}
	
	void delete_max_heap(){
		
		if(size == 0){
			cout << "array is empty\n";
			return;
		}
		
		arr[1] = arr[size];
		size--;
		
		heapify_down(1);
		
	}
	
	void heapify_down(int index){
		
		int largest = index;
		int left = 2 * index;
		int right = 2 * index + 1;
		
		if(left <= size && arr[left] > arr[largest]){
			largest = left;
		}
		
		if(right <= size && arr[right] > arr[largest]){
			largest = right;
		}
		
		if(largest != index){
			swap(arr[largest], arr[index]);
			heapify_down(largest);
		}
	}
	
	int heap_sort(){
		
		int org_size = size;
		for(int i=size ; i>1; i--){
			swap(arr[1],arr[size]);
			size--;
			heapify_down(1);
		}
		
		size = org_size;
		
	}
	
	void print_max_heap(){
    	
    	cout << "Max heap: ";
    	for(int i=1; i<=size; i++){
    		cout << arr[i] << " ";
		}
		cout << endl;
	}
	
	
};

int main(){
	
	Max_Heap m(5);
	
	m.insert_max_heap(5);
	m.insert_max_heap(2);
	m.insert_max_heap(4);
	m.insert_max_heap(7);
	m.insert_max_heap(9);
	
	m.print_max_heap();	
	
	cout << "\nAfter deletion\n";
	m.delete_max_heap();
	m.print_max_heap();
	
	cout << "\nAfter heap sort\n";
	m.heap_sort();
	m.print_max_heap();
	
	return 0;
}
