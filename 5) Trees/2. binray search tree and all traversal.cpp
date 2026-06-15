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

Node* minimum_in_bst(Node* root){
    
	Node* temp = root;
    while(temp->left != NULL){
        temp = temp->left;
    }
    return temp;
}
    
Node* insert_bst(Node* root, int d){
    if(root == NULL){
        root = new Node(d);
        return root;
    } 
	else if(d > root->data){
        root->right = insert_bst(root->right, d);
    } 
	else{
        root->left = insert_bst(root->left, d);
    }
    return root;
}

void create_bst(Node*& root){
    int data = 1;

    while(data != -1){
        cout << "Enter data (-1 to stop): ";
        cin >> data;
        if(data != -1){ 
            root = insert_bst(root, data);
        }
    }
}

void search_in_bst(Node* root, int v){
	
	if(root == NULL){
		cout << endl << endl << v << " not found in bst";
		return;
	}
	
	if(root->data == v){
		cout << endl << endl << v << " found in bst";
		return;
	}
		
	if(v > root->data){
		search_in_bst(root->right,v);
	}
	else{
		search_in_bst(root->left,v);
	}
	
}

Node* delete_in_bst(Node* root,int d){
	
	if(root == NULL){
		// not found;
		return NULL;
	}
	
	if(d > root->data){
		root->right = delete_in_bst(root->right,d);
	}
	else if(d < root->data){
		root->left = delete_in_bst(root->left,d);	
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
		Node* min_node = minimum_in_bst(root->right);
		root->data = min_node->data;
		root->right = delete_in_bst(root->right, min_node->data);
	}	
	
	return root;
	
}

void level_order_traversal(Node* root){
    if(root == NULL) return;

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
    
	if(root == NULL){
        return;
    }
    
    in_order_traversal(root->left);
    cout << root->data << " ";
    in_order_traversal(root->right);
}

void pre_order_traversal(Node* root){
   
    if(root == NULL){
        return;
    }
    
    cout << root->data << " ";
    pre_order_traversal(root->left);
    pre_order_traversal(root->right);
}

void post_order_traversal(Node* root){
    
	if(root == NULL){
        return;
    }
    
    post_order_traversal(root->left);
    post_order_traversal(root->right);
    cout << root->data << " ";
}

int main(){
    Node* root = NULL;

    //create_bst(root);
    
    root = insert_bst(root, 10);
    root = insert_bst(root, 5);
    root = insert_bst(root, 15);
    root = insert_bst(root, 3);
    root = insert_bst(root, 7);
    root = insert_bst(root, 12);
    root = insert_bst(root, 18);

    cout << "\nLevel order traversal:\n";
    level_order_traversal(root);

    cout << "\nIn order traversal:\n";
    in_order_traversal(root);

    cout << "\n\nPre order traversal:\n";
    pre_order_traversal(root);

    cout << "\n\nPost order traversal:\n";
    post_order_traversal(root);
    
    search_in_bst(root,18);
    
    delete_in_bst(root,7);
    cout << "\n\nAfter deletion of 7" << endl;
    level_order_traversal(root);

    return 0;
}
