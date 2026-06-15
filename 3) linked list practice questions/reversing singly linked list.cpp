#include<iostream>

using namespace std;

class Node{
	
	public:
	
	int data;
	Node* next;
	
	Node(int d){
		data = d;
		next = NULL;
	}
};

void insert(Node* &head, Node* &tail, int d){
	Node* temp = new Node(d);
	if(head == NULL){
		head = temp;
		tail = temp;
	}
	else{
		tail->next = temp;
		tail = temp;
	}
}

void print(Node* &head, Node* &tail){
	Node* temp = head;
	
	while(temp != NULL){
		cout << temp->data << " ";
		temp = temp->next;
	}
	cout << "\nHead data: " << head->data << " and Tail data: "  << tail->data << endl;
}

void reverse(Node* &head, Node* &tail){
	Node* prev = NULL;
	Node* curr = head;
	Node* forward = NULL;
	
	while(curr != NULL){
		forward = curr->next;
        curr->next = prev;
        prev = curr;
        curr = forward;
	}
	
	Node* temp = head;
    head = tail;
    tail = temp;
}

void reverse_till_n(Node* &head, Node* &tail, int n){
    Node* prev = NULL;
    Node* curr = head;
    Node* forward = NULL;
    
    int count = 0;
    while(curr != NULL && count < n){
        forward = curr->next;
        curr->next = prev;
        prev = curr;
        curr = forward;
        count++;
    }
    
    head = prev;
    
    Node* temp = head;
    if(curr != NULL){
        while(temp->next != NULL){
            temp = temp->next;
        }
        temp->next = curr;
    }
    else{
    	temp = head;
  		while(temp->next != NULL){
        temp = temp->next;
    	}
    	tail = temp;	
	}
    
}

int main(){
	
	Node* head = NULL;
	Node* tail = NULL;
	
	insert(head,tail,1);
	insert(head,tail,3);
	insert(head,tail,5);
	insert(head,tail,7);
	insert(head,tail,9);
	
	cout << "Before reversing Linked list:\n";
	print(head,tail);
	
	reverse(head,tail);
	
	cout << "\nAfter reversing Linked list:\n";
	print(head,tail);
	
	Node* head1= NULL;
	Node* tail1 = NULL;
	
	insert(head1,tail1,1);
	insert(head1,tail1,2);
	insert(head1,tail1,3);
	insert(head1,tail1,4);
	insert(head1,tail1,5);
	
	cout << "Before reversing Linked list till 3:\n";
	print(head1,tail1);
	
	reverse_till_n(head1,tail1,5);
	
	cout << "\nAfter reversing Linked list till 3:\n";
	print(head1,tail1);
	
	return 0;
}
