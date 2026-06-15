#include <iostream>

using namespace std;

//   DOUBLY LINKED LIST

class Node{
	
	public:
	
	int data;
	Node* prev;
	Node* next;
	
	Node(int d){
		data = d;
		prev = NULL;
		next = NULL;
	}	
};

void insertAtHead(Node* &head, Node* &tail, int d){
	if(head == NULL){
		Node* temp = new Node(d);
		head = temp;
		tail = temp;
		tail->next = head;
		head->prev = tail;
	}
	else{
		Node* temp = new Node(d);
		temp->next = head;
		head->prev = temp;
		head = temp;
		tail->next = head;
		head->prev = tail;
	}	
}

void insertAtTail(Node* &head, Node* &tail, int d){
	if(head == NULL){
		Node* temp = new Node(d);
		head = temp;
		tail = temp;
		tail->next = head;
		head->prev = tail;
	}
	else{
		Node* temp = new Node(d);
		tail->next = temp;
		temp->prev = tail;
		tail = temp;
		tail->next = head;
		head->prev = tail;
	}
}

void insertAtPos(Node* &head, Node* &tail, int d, int pos){
	
	if(pos==1){
		insertAtHead(head,tail,d);
		return;
	}
	
	Node* temp = head;
	
	int curr_pos = 1;
	
	while(curr_pos < pos-1){
		temp = temp->next;
		curr_pos++;
	}
	
	if(temp->next == head){
		insertAtTail(head,tail,d);
		return;
	}
	
	Node* nodeAtPos = new Node(d);
	nodeAtPos->next = temp->next;
	temp->next->prev = nodeAtPos;
	nodeAtPos->prev = temp;
	temp->next = nodeAtPos;
}

void update(Node* &head, int d, int pos){
	Node* temp = head;
	int curr_pos = 1;
	
	while(curr_pos < pos){
		temp = temp->next;
		curr_pos++;
	}
	temp->data = d;
}

void deleteNode(Node* &head, Node* &tail, int pos){
	if(pos == 1){
		Node* temp = head;
		temp->next->prev = NULL;
		head = head->next;
		tail->next = head;
		head->prev = tail;
		delete temp;
	}
	else{
		Node* curr = head;
		Node* prev;
		
		int count = 1;
		while(count < pos){
			prev = curr;
			curr = curr->next;
			count++;
		}
		
		curr->prev = NULL;
		prev->next = curr->next;
		if(curr->next != NULL){
			curr->next->prev = prev;
		}
		if(curr->next == head){
			tail = prev;
			tail->next = head;
			head->prev = tail;
		}
		delete curr;
		
	}
}

void print(Node* &head, Node* &tail){
	Node* temp = head;
	
	do{
		cout << temp->data << " ";
		temp = temp->next;
	}while(temp != head);
	
	cout << "\nHead data: " << head->data << " and head prev: " << head->prev->data << "\nTail data: "  << tail->data << " and Tail next: " << tail->next->data << endl;
}

int main(){

	Node* head = NULL;
	Node* tail = NULL;
	
	insertAtHead(head,tail,2);
	
	cout << "DOUBLY LINKED LIST:\n";
	print(head,tail);
	
	cout << "\nAdding at head:\n";
	insertAtHead(head,tail,1);
	print(head,tail);
	
	cout << "\nAdding at tail:\n";
	insertAtTail(head,tail,3);
	print(head,tail);
	
	cout << "\nAdding at Position 1 (head):\n";
	insertAtPos(head,tail,0,1);
	print(head,tail);
	
	cout << "\nAdding at last Position (tail):\n";
	insertAtPos(head,tail,4,5);
	print(head,tail);
	
	cout << "\nAdding at random Position (3):\n";
	insertAtPos(head,tail,6,3);
	print(head,tail);
	
	cout << "\nUpdating a node at Position 5:\n";
	update(head,12,5);
	print(head,tail);
	
	cout << "\nDeleting a node at Position 1 (head):\n";
	deleteNode(head,tail,1);
	print(head,tail);
	
	cout << "\nDeleting a node at random Position 3:\n";
	deleteNode(head,tail,3);
	print(head,tail);
	
	cout << "\nDeleting a node at last Position (tail):\n";
	deleteNode(head,tail,4);
	print(head,tail);
	
	return 0;
}
