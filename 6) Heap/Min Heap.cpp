#include<iostream>
using namespace std;

class Min_Heap{
	
	public:
		
	int* arr;
	int capacity;
	int size;
	
	Min_Heap(int c){
		capacity = c;
		size = 0;
		arr = new int[c+1];
	}
	
	void insert_min_heap(int v){
		
		if(size == capacity){
			cout << "array is full\n";
			return;
		}
		
		arr[++size] = v;
		
		int index = size;
		while(index > 1 && arr[index] < arr[index / 2]){
			swap(arr[index], arr[index / 2]);
            index = index / 2;
			
		}
		
	}
	
	void delete_min_heap(){
		
		if(size == 0){
			cout << "array is empty\n";
			return;
		}
		
		arr[1] = arr[size];
		size--;
		
		heapify_down(1);
		
	}
	
	void heapify_down(int index){
		
		int smallest = index;
		int left = 2 * index;
		int right = 2 * index + 1;
		
		if(left <= size && arr[left] < arr[smallest]){
			smallest = left;
		}
		
		if(right <= size && arr[right] < arr[smallest]){
			smallest = right;
		}
		
		if(smallest != index){
			swap(arr[smallest], arr[index]);
			heapify_down(smallest);
		}
	}
	
	void print_min_heap(){
    	
    	cout << "Min heap: ";
    	for(int i=1; i<=size; i++){
    		cout << arr[i] << " ";
		}
		cout << endl;
	}
	
	
};

int main(){
	
	Min_Heap m(5);
	
	m.insert_min_heap(5);
	m.insert_min_heap(2);
	m.insert_min_heap(4);
	m.insert_min_heap(7);
	m.insert_min_heap(9);
	
	m.print_min_heap();	
	
	m.delete_min_heap();
	m.print_min_heap();
	
	return 0;
}
