#include<iostream>
#include<vector>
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

int find_height(Node* root){
	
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
    return find_height(root->left) - find_height(root->right);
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
	
	node_to_rotate->height = 1 + max( find_height(node_to_rotate->left), find_height(node_to_rotate->right) ); 
	left_node->height = 1 + max( find_height(left_node->left), find_height(left_node->right) ); 
	
	return left_node;
}

Node* rotate_left(Node* node_to_rotate){
	
	Node* right_node = node_to_rotate->right;
	Node* left_sub_tree = right_node->left;
	
	right_node->left = node_to_rotate;
	node_to_rotate->right = left_sub_tree;
	
	node_to_rotate->height = 1 + max( find_height(node_to_rotate->left), find_height(node_to_rotate->right) ); 
	right_node->height = 1 + max( find_height(right_node->left), find_height(right_node->right) ); 
	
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
    
    root->height = 1 + max( find_height(root->left), find_height(root->right) );
    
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
		return NULL;
	}
	
	if(d > root->data){
		root->right = delete_avl(root->right,d);
	}
	else if(d < root->data){
		root->left = delete_avl(root->left,d);	
	}
	else{
		
		if(root->left == NULL && root->right == NULL){
			delete root;
			return NULL;
		}
		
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
		
		Node* min_node = find_min_node(root->right);
		root->data = min_node->data;
		root->right = delete_avl(root->right, min_node->data);
	}
	
    if(root == NULL){
        return root;
    }

    root->height = 1 + max( find_height(root->left), find_height(root->right) );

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

Node* search_avl(Node* root, int d){
	
	Node* temp = root;
	int i=0;
	bool found = false;
	
	while(temp != NULL){
		
		if(d > temp->data){
			temp = temp->right;
		}
		else if(d < temp->data){
			temp = temp->left;
		}
		else{
			cout << "\nfound " << d << " at index: " << i << endl;
			found = true;
			break;
		}
		
		i++;
	}
	
	if(!found){
		cout << "\nnot found " << d << " is now insered in avl\n";
		root = insert_avl(root,d);
	}
	
	return root;	
}

void in_order_arr(Node* root, vector<int>& arr){
	
	if(root == NULL){
		return;
	}
	
	in_order_arr(root->left,arr);
    arr.push_back(root->data);
    in_order_arr(root->right,arr);
}

void kth_smalles_largest(Node* root, int k_s, int k_l){
	
	vector <int> arr;
	
	in_order_arr(root,arr);
	
	if(k_s > arr.size()){
		cout << endl << k_s << "th smallest not found\n";
	}
	else{
		cout << k_s << "th smallest element: " << arr[k_s - 1] << endl;
		
		Node* temp = root;
        while(temp != NULL){
            
			if(arr[k_s - 1] < temp->data){
                temp = temp->left;
            } 
			else if(arr[k_s - 1] > temp->data){
                temp = temp->right;
            } 
			else{
				cout << "Left height of "<< arr[k_s - 1] << ": " << find_height(temp->left) << endl;
    			cout << "Right height of "<< arr[k_s - 1] << ": " << find_height(temp->right) << endl << endl;
                break;
            }
        }
        
	}
	
	if(k_l > arr.size()){
		cout << k_l << "th largest not found\n";
	}
	else{
		cout << k_l << "th largest element: " << arr[ arr.size() - k_l] << endl;
		
		Node* temp = root;
        while(temp != NULL){
            
			if(arr[ arr.size() - k_l] < temp->data){
                temp = temp->left;
            } 
			else if(arr[ arr.size() - k_l] > temp->data){
                temp = temp->right;
            } 
			else{
				cout << "Left height of "<< arr[ arr.size() - k_l] << ": " << find_height(temp->left) << endl;
    			cout << "Right height of "<< arr[ arr.size() - k_l] << ": " << find_height(temp->right) << endl << endl;
                break;
            }
        }
        
	}
	
}

void in_order(Node* root){
	
	if(root == NULL){
		return;
	}	
	
	in_order(root->left);
	cout << root->data << " ";
	in_order(root->right);
}

void pre_order(Node* root){
	
	if(root == NULL){
		return;
	}	
	
	cout << root->data << " ";
	pre_order(root->left);
	pre_order(root->right);
}

void post_order(Node* root){
	
	if(root == NULL){
		return;
	}	
	
	post_order(root->left);
	post_order(root->right);
	cout << root->data << " ";
}

int main(){
	
	Node* root = NULL;
	
	for(int i=1; i<=7; i++){
		root = insert_avl(root,i);
	}
	
	kth_smalles_largest(root,4,1);
	
	return 0;
}

