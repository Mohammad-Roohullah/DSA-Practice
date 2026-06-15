#include<iostream>
using namespace std;

const int MAX = 10;

class Node{
	
	public:
	int data;
    Node* next;
    
	Node(int d){
        data = d;
        next = NULL;
    }
};

class Stack{

	public:
    Node* head;
	int size;
    
	Stack(){
	 	head = NULL;
	 	size = 0;
	}

    bool isEmpty(){
        return head == NULL;
    }
    
    bool isFull(){
		return size >= MAX;
	}

    void push(int d){
    	
        if(isFull()){
            cout << "\nStack Overflow";
            return;
        }
		
		Node* new_node = new Node(d);
        new_node->next = head;
        head = new_node;
        size++;
    }

    void pop(){

        if (isEmpty()){
            cout << "\nStack Underflow" << endl;
            return;
        }

        Node* temp = head;
        head = head->next;
        delete temp;
    	size--;
    }

    int peek(){

        if(!isEmpty()){
        	return head->data;
		}   
        else{
            cout << "\nStack is empty";
        }
    }
    
    void display(){
    	
    	if(isEmpty()){
    		cout << "Stack is empty" << endl;
    		return;
		}
		
		Node* temp = head;
		while(temp != NULL){
			cout << temp->data << " <- ";
			temp = temp->next;
		}
		cout << endl;
    	
	}
};

int main(){

    Stack s;
    
    cout << "Adding four elements..." << endl;

    s.push(11);
    s.push(22);
    s.push(33);
    s.push(44);
    
    s.display();

    cout << "\nTop element is " << s.peek() << endl;

    cout << "\nRemoving two elements..." << endl;
    s.pop();
    s.pop();
    s.display();

    cout << "\nTop element is " << s.peek() << endl;

    return 0;
}

