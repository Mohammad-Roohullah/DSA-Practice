#include<iostream>
using namespace std;

class Node{
	
	public:
	
	int data;
	int height;
	Node* left;
	Node* right;
		
	Node(int d){
		data = d;
		height = 1;
		left = NULL;
		right = NULL;
	}
	
};

///// AVL tree insertion and deletion /////

int find_height_of_node(Node* root){
	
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
    return find_height_of_node(root->left) - find_height_of_node(root->right);
}

Node* find_min_node(Node* root){
	
	while(root->left != NULL){
		root = root->left;
	}
	
	return root;
}

Node* rotate_right(Node* node_to_rotate){
	
	Node* left_node = node_to_rotate->left;
	Node* right_sub_tree = left_node->right;
	
	left_node->right = node_to_rotate;
	node_to_rotate->left = right_sub_tree;
	
	node_to_rotate->height = 1 + max( find_height_of_node(node_to_rotate->left), find_height_of_node(node_to_rotate->right) ); 
	left_node->height = 1 + max( find_height_of_node(left_node->left), find_height_of_node(left_node->right) ); 
	
	return left_node;
}

Node* rotate_left(Node* node_to_rotate){
	
	Node* right_node = node_to_rotate->right;
	Node* left_sub_tree = right_node->left;
	
	right_node->left = node_to_rotate;
	node_to_rotate->right = left_sub_tree;
	
	node_to_rotate->height = 1 + max( find_height_of_node(node_to_rotate->left), find_height_of_node(node_to_rotate->right) ); 
	right_node->height = 1 + max( find_height_of_node(right_node->left), find_height_of_node(right_node->right) ); 
	
	return right_node;
}

Node* insert_avl(Node* root, int d){
    
	if(root == NULL){
        return new Node(d); 
    }

    if(d < root->data){
        root->left = insert_avl(root->left, d);
    } 
	else if(d > root->data){
        root->right = insert_avl(root->right, d);
    } 
	else{
        return root; 
    }
    
    root->height = 1 + max( find_height_of_node(root->left), find_height_of_node(root->right) );
    
    int balance = get_balance(root);
    
    if(balance > 1 && d < root->left->data){
    	return rotate_right(root);
	}
	
	if(balance < -1 && d > root->right->data){
		return rotate_left(root);
	}
	
	if(balance > 1 && d > root->left->data){
		root->left = rotate_left(root->left);
		return rotate_right(root);
	}
	
	if(balance < -1 && d < root->right->data){
		root->right = rotate_right(root->right);
		return rotate_left(root);
	}
	
	return root;
}

Node* delete_avl(Node* root, int d){
	
	if(root == NULL){
		// not found;
		return NULL;
	}
	
	if(d > root->data){
		root->right = delete_avl(root->right,d);
	}
	else if(d < root->data){
		root->left = delete_avl(root->left,d);	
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
		Node* min_node = find_min_node(root->right);
		root->data = min_node->data;
		root->right = delete_avl(root->right, min_node->data);
	}
	
	// if the tree had only one node then return
    if(root == NULL){
        return root;
    }

    // update the height of the current node
    root->height = 1 + max( find_height_of_node(root->left), find_height_of_node(root->right) );

    // balance the node
    int balance = get_balance(root);

    // Left Left Case
    if(balance > 1 && get_balance(root->left) >= 0){
        return rotate_right(root);
    }
    
	// Right Right Case
    if(balance < -1 && get_balance(root->right) <= 0){
        return rotate_left(root);
    }

    // Left Right Case
    if(balance > 1 && get_balance(root->left) < 0){
        root->left = rotate_left(root->left);
        return rotate_right(root);
    }
    
    // Right Left Case
    if(balance < -1 && get_balance(root->right) > 0){
        root->right = rotate_right(root->right);
        return rotate_left(root);
    }

    return root;
}


///// binary search tree insertion and deletion /////

Node* find_min_node(Node* root){
	
	while(root->left != NULL){
		root = root->left;
	}
	
	return root;
}

Node* insert_bst(Node* root, int d){
	
	if(root == NULL){
		return new Node(d);
	}
	
	if(d > root->data){
		root->right = insert_bst(root->right,d);
	}
	else{
		root->left = insert_bst(root->left,d);	
	}
	
	return root;
}

Node* delete_bst(Node* root,int d){
	
	if(root == NULL){
		// not found;
		return NULL;
	}
	
	if(d > root->data){
		root->right = delete_bst(root->right,d);
	}
	else if(d < root->data){
		root->left = delete_bst(root->left,d);	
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
		Node* min_node = find_min_node(root->right);
		root->data = min_node->data;
		delete_bst(root->right, min_node->data);
	}	
	
	return root;
	
}

int main(){
	
	
	
	return 0;
}
