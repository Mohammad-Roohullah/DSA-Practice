#include <iostream>

using namespace std;

class Queue{

    int* arr;
    int front;
    int rear;
    int capacity;
    int size;

	public:
    
	Queue(int c){
        capacity = c;
        arr = new int[c];
        front = 0;
        rear = 0;
        size = 0;
    }

    ~Queue() {
        delete[] arr;
    }

    void enqueue(int v){
        
		if(size == capacity){
            cout << "Queue is full" << endl;
            return;
        }
        
		arr[rear] = v;
        rear = (rear + 1) % capacity;
        size++;
    }

    void dequeue(){
        if(size == 0){
            cout << "Queue is empty" << endl;
            return;
        }
        
        int value = arr[front];
        front = (front + 1) % capacity;
        size--;
        cout << "Value: " << value << " dequeued" << endl;
    }

    void peek(){
        if(size == 0){
            cout << "Queue is empty" << endl;
            return;
        }
        cout << "Top value: " << arr[front] << endl;
    }

    bool isEmpty(){
        return size == 0;
    }

    void print(){
        for (int i = 0; i < size; i++) {
            cout << arr[(front + i) % capacity] << " ";
        }
        cout << endl;
    }
};

int main() {
    Queue q(5);

    q.enqueue(1);
    q.enqueue(2);
    q.enqueue(3);
    q.enqueue(4);
    q.enqueue(5);

    q.print();
    q.peek();
    q.enqueue(6);

    q.dequeue();
    q.dequeue();
    q.dequeue();
    q.print();
    q.dequeue();
    q.dequeue();
    q.dequeue();

    return 0;
}
