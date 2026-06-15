#include<iostream>

using namespace std;

//   SINGLY LINKED LIST

class Node{
	
	public:
	
	int data;
	Node* next;
	
	Node(int d){
		data = d;
		next = NULL;
	}
};

void insertAtHead(Node* &head, Node* &tail, int d){
	Node* temp = new Node(d);
	if(head == NULL){
		head = temp;
		tail = temp;
	}
	else{
		temp->next = head;
		head = temp;	
	}
}

void insertAtTail(Node* &head, Node* &tail, int d){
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
	
	if(temp->next == NULL){
		insertAtTail(head,tail,d);
		return;
	}
	
	Node* nodeAtPos = new Node(d);
	nodeAtPos->next = temp->next;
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
		head = head->next;
		temp->next = NULL;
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
		if(curr == tail){
            prev->next = NULL;  
            tail = prev;        
        }
		else{
            prev->next = curr->next;  
        }
		curr->next = NULL;
		delete curr;
		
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

int main(){
	
	Node* head = NULL;
	Node* tail = NULL;
	insertAtHead(head,tail,2);
	
	cout << "NODE:\n";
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
	insertAtPos(head,tail,5,5);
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
	
	cout << "\nDeleting a node at random Position (4):\n";
	deleteNode(head,tail,4);
	print(head,tail);
	
	cout << "\nDeleting a node at last Position (tail):\n";
	deleteNode(head,tail,4);
	print(head,tail);
	
	return 0;
}
