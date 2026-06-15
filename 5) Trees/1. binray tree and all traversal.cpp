#include <iostream>
#include <queue>

using namespace std;

class Node{
	
	public:
	
	int data;
	Node* left;
	Node* right;
	
	Node(int d){
		data = d;
		left = NULL;
		right = NULL;
	}
};

Node* create_tree(Node* root){
	
	int d;
	cout << "Enter data for root: ";
	cin >> d;
	
	if(d == -1){
		return NULL;
	}
	
	root = new Node(d);
	
	cout << "Enter data for for left of " << d << ":\n";
	root->left = create_tree(root->left);
	
	cout << "Enter data for for right of " << d << ":\n";
	root->right = create_tree(root->right);
	
	return root;	

}

void level_order_traversal(Node* root){
	
	if (root == NULL) return;
	
	queue<Node*> q;
	
	q.push(root);
	q.push(NULL);
	
	while(!q.empty()){
		
		Node* temp = q.front();
		q.pop();
		
		if(temp == NULL){
			cout << endl;
			
			if(!q.empty()){
				q.push(NULL);
			}
		}
		else{
			cout << temp->data << " ";
			if(temp->left){
				q.push(temp->left);
			}
			if(temp->right){
				q.push(temp->right);
			}
		}
	}
}

void in_order_traversal(Node* root){
	
	//  L N R
	
	if(root == NULL){
		return;
	}
	
	in_order_traversal(root->left);
	cout << root->data << " ";
	in_order_traversal(root->right);
	
}

void pre_order_traversal(Node* root){
	
	//  N l R
	
	if(root == NULL){
		return;
	}
	
	cout << root->data << " ";
	pre_order_traversal(root->left);
	pre_order_traversal(root->right);
	
}

void post_order_traversal(Node* root){
	
	//  N l R
	
	if(root == NULL){
		return;
	}
	
	post_order_traversal(root->left);
	post_order_traversal(root->right);
	cout << root->data << " ";
	
}


int main(){
	
	// 1 3 7 -1 -1 11 -1 -1 5 17 -1 -1 -1
	Node* root = create_tree(root);
		
	cout << "\n\nLevel order traversal:\n";	
	level_order_traversal(root);
	
	cout << "\nIn order traversal:\n";	
	in_order_traversal(root);
	
	cout << "\n\nPre order traversal:\n";	
	pre_order_traversal(root);
	
	cout << "\n\nPost order traversal:\n";	
	post_order_traversal(root);
	
	return 0;
}
