#include <iostream>
using namespace std;

class Node{
    
	public:
    int value;
    Node* next;

    Node(int v){
        value = v;
        next = NULL;
    }
};

class Queue{
    
    Node* front;
	Node* rear;
    int size;

    public:
        
	Queue(){
        front = NULL;
        rear = NULL;
        size = 0;
    }

    void enqueue(int v){
            
		Node* newNode = new Node(v);
    	if(rear == NULL){
            front = newNode;
            rear = newNode;
        } 
		else{
            rear->next = newNode;
            rear = newNode;
        }
        size++;
            
    }

    void dequeue(){
            
		if(front == NULL){
            cout << "Queue is empty" << endl;
            return;
        }
            
        int value = front->value;
        Node* temp = front;
    	front = front->next;
            
		size--;
        delete temp;
        cout << "Value: " << value  << " dequeued" << endl;
    }

    void peek(){
        if (front == NULL){
            cout << "Queue is empty" << endl;
        }
        cout << "Top value: " << front->value << endl;
    }

    bool isEmpty(){
        return size == 0;
    }

    void print(){
            
		Node* temp = front;
        while(temp != NULL){
            cout << temp->value << " ";
            temp = temp->next;
        }
        cout << endl;
            
    }
};

int main(){
	
	Queue q;
	
	q.enqueue(1);
   	q.enqueue(2);
   	q.enqueue(3);
   	q.enqueue(4);
   	q.enqueue(5);
   	
	q.print();
	q.peek();
	
	q.dequeue();
   	q.dequeue();
   	q.dequeue();
   	q.dequeue();
   	q.dequeue();
   	q.dequeue();
   
    return 0;
}
