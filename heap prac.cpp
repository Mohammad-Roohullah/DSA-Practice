#include<iostream>
using namespace std;

class max_heap{
	
	public:
	
	int *arr;
	int capacity;
	int size;
	
	max_heap(int c){
		capacity = c;
		size = 0;
		arr = new int[c+1];
	}
	
	int insert(int v){
		
		heapify(1);
		
		arr[++size] = v;
		int index = size;
		
		while(index > 1 && arr[index] > arr[index / 2]){
			swap(arr[index], arr[index/2]);
			index = index /2;
		}
		
		heap_sort();
	}
	
	int delete_mh(){
		
		arr[1] = arr[size--];
		
		heapify(1);
	}
	
	int heapify(int index){
		
		int largest = index;
		int left = index*2;
		int right = index*2 + 1;
		
		if(left <=size && arr[left] > arr[largest]){
			largest = left;
		}
		if(right <=size && arr[right] > arr[largest]){
			largest = right;
		}
		if(largest != index){
			swap(arr[largest], arr[index]);
			heapify(largest);
		}
	}
	
	int heap_sort(){
		
		int org_size = size;
		for(int i=size ; i>1; i--){
			swap(arr[1],arr[size]);
			size--;
			heapify(1);
		}
		
		size = org_size;
		
	}
	
	void print_max_heap(){
    	
    	cout << "Max heap: ";
    	for(int i=1; i<=size; i++){
    		cout << arr[i] << " ";
		}
		cout << endl << endl;
	}
};


int main(){
	
	max_heap m(6);
	
	m.insert(45);
	m.insert(20);
	m.insert(35);
	
	m.print_max_heap();
	
	m.insert(10);
	m.print_max_heap();
	m.insert(50);
	m.insert(30);
	m.print_max_heap();
	
	return 0;
}
