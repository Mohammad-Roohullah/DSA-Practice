#include <iostream>
using namespace std;

class hash_table{
   
    public:
   
    int *table;
    int size;
    int capacity;

    hash_table(int c){
        capacity = c;
        size = 0;
        table = new int[c];
        for(int i = 0; i < c; i++){
            table[i] = -1;
        }
    }

    void linear_insert(int key){
       
        if(float(size) / capacity >= 0.7){
            rehash();
        }

        int index = key % capacity;

        for(int i = 0; i < capacity; i++){
            
			if(table[(index + i) % capacity] == -1){
                
				table[(index + i) % capacity] = key;
                size++;
                break;
            }
        }
    }

    void quadratic_insert(int key){
        if(float(size) / capacity >= 0.7){
            rehash();
        }

        int index = key % capacity;

        for(int i = 0; i < capacity; i++){
            
			if(table[(index + i * i) % capacity] == -1){
                
				table[(index + i * i) % capacity] = key;
                size++;
                break;
            }
        }
    }

    void double_insert(int key){
        if(float(size) / capacity >= 0.7){
            rehash();
        }

        int index = key % capacity;
        int step = 1 + (key % (capacity - 1));

        for(int i = 0; i < capacity; i++){
            
			if(table[(index + i * step) % capacity] == -1){
                
				table[(index + i * step) % capacity] = key;
                size++;
                break;
            }
        }
    }

    void rehash(){
       
	    int *old_table = table;
        int old_capacity = capacity;
        capacity *= 2;
        table = new int[capacity];
        
		for(int i = 0; i < capacity; i++){
            table[i] = -1;
        }

        for(int i = 0; i < old_capacity; i++){
            if(old_table[i] != -1){
                linear_insert(old_table[i]); // Use linear insert to rehash the old keys
            }
        }

        delete[] old_table; // Don't forget to free the old memory
    }
   
    void delete_hash(int key){
       
        int i=0;
        int index = key % capacity;
       
        while(table[ (index + i) % capacity ] != -1){
           
            if(table[ (index + i) % capacity ] == key){
                table[ (index + i) % capacity ] = -1;
                size --;
                // found and deleted
                return;
            }
            i++;
           
        }
        //not found
        return;
    }
   
    bool search(int key){
       
        int i=0;
        int index = key % capacity;
       
        while(table[ (index + i) % capacity ] != -1){
           
            if(table[ (index + i) % capacity ] == key){
                // found
                return true;
            }
            i++;
           
        }
        //not found
        return false;
    }
    
    void print_hash(){
        for(int i = 0; i < capacity; i++){
            
			if(table[i] != -1){
            	cout << "Index " << i << ": " << table[i] << endl;
			}    
        }
    }
    
};

int main(){
    // Example usage
    hash_table ht(10);
    ht.linear_insert(5);
    ht.linear_insert(15);
    ht.linear_insert(25);
    ht.linear_insert(35);
    ht.print_hash();

    // Further operations can be added here to test.

    return 0;
}
