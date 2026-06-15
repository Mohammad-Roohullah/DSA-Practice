#include <iostream>
using namespace std;

class Node{
	
	public:
    
	int data;
    Node* left;
    Node* right;
    int height;

    Node(int d){
        data = d;
        left = NULL;
        right = NULL;
        height = 1; 
    }
};

int height(Node* root){
    if(root == NULL){
        return 0;
    }
    return root->height;
}

int max(int a, int b){
    return (a > b) ? a : b;
}

int get_balance(Node* root){
    if(root == NULL){
        return 0;
    }
    return height(root->left) - height(root->right);
}

Node* min_value_node(Node* root){
    Node* current = root;
    
	while(current->left != NULL){
        current = current->left;
    }
    return current;
}

Node* rightRotate(Node* nodeToRotate){
    
	Node* leftChild = nodeToRotate->left;
    Node* rightSubtree = leftChild->right;

    leftChild->right = nodeToRotate;
    nodeToRotate->left = rightSubtree;

    nodeToRotate->height = max(height(nodeToRotate->left), height(nodeToRotate->right)) + 1;
    leftChild->height = max(height(leftChild->left), height(leftChild->right)) + 1;

    return leftChild;
}

Node* leftRotate(Node* nodeToRotate){
    
	Node* rightChild = nodeToRotate->right;
    Node* leftSubtree = rightChild->left;

    rightChild->left = nodeToRotate;
    nodeToRotate->right = leftSubtree;

    nodeToRotate->height = max(height(nodeToRotate->left), height(nodeToRotate->right)) + 1;
    rightChild->height = max(height(rightChild->left), height(rightChild->right)) + 1;

    return rightChild;
}


Node* insert(Node* root, int key){
    if(root == NULL){
        return new Node(key); 
    }

    if(key < root->data){
        root->left = insert(root->left, key);
    } 
	else if(key > root->data){
        root->right = insert(root->right, key);
    } 
	else{
        return root; 
    }

    root->height = 1 + max(height(root->left), height(root->right));

    int balance = get_balance(root);

    if(balance > 1 && key < root->left->data){
        return rightRotate(root);
    }

    if(balance < -1 && key > root->right->data){
        return leftRotate(root);
    }

    if(balance > 1 && key > root->left->data){
        root->left = leftRotate(root->left);
        return rightRotate(root);
    }

    if(balance < -1 && key < root->right->data){
        root->right = rightRotate(root->right);
        return leftRotate(root);
    }

    return root;
}

Node* deleteNode(Node* root, int key){
    if(root == NULL){
        return root;
    }

    if(key < root->data){
        root->left = deleteNode(root->left, key);
    } 
	else if(key > root->data){
        root->right = deleteNode(root->right, key);
    } 
	else{
		
        // no child
		if(root->left == NULL && root->right == NULL){
			delete root;
			return NULL;
		}
		
		// one child
		if(root->left == NULL){
			Node* temp = root->right;
			delete root;
			return temp;
		}
		else if(root->right == NULL){
			Node* temp = root->left;
			delete root;
			return temp;
		}
		
		// two childs
		Node* min_node = min_value_node(root->right);
		root->data = min_node->data;
		root->right = deleteNode(root->right, min_node->data);
    }

    // ifthe tree had only one node then return
    if(root == NULL){
        return root;
    }

    root->height = 1 + max(height(root->left), height(root->right));

    int balance = get_balance(root);

    // Left Left Case
    if(balance > 1 && get_balance(root->left) >= 0){
        return rightRotate(root);
    }

    // Left Right Case
    if(balance > 1 && get_balance(root->left) < 0){
        root->left = leftRotate(root->left);
        return rightRotate(root);
    }

    // Right Right Case
    if(balance < -1 && get_balance(root->right) <= 0){
        return leftRotate(root);
    }

    // Right Left Case
    if(balance < -1 && get_balance(root->right) > 0){
        root->right = rightRotate(root->right);
        return leftRotate(root);
    }

    return root;
}

void in_order(Node* root){
    if(root != NULL){
        in_order(root->left);
        cout << root->data << " "; 
        in_order(root->right);
    }
}

int main(){
    Node* root = NULL;

    root = insert(root, 10);
    root = insert(root, 20);
    root = insert(root, 30);
    root = insert(root, 40);
    root = insert(root, 50);
    root = insert(root, 25);

    in_order(root);
    
    root = deleteNode(root, 30);
    cout << "\nAfter deletion of 30: ";
    in_order(root);

    return 0;
}
