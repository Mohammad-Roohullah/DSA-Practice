#include <iostream>
#include <string>

using namespace std;

#define MAX 100

class Stack{
    char arr[MAX];  
    int top;       

	public:
    Stack(){
		top = -1;
	}

    void push(char value){
        
		if(isFull()){
            cout << "Stack Overflow" << endl;
        } 
		else{
            arr[++top] = value;
        }
    }

    char pop(){
        
		if(isEmpty()){
            cout << "Stack Underflow" << endl;
        } 
		else{
            return arr[top--];
        }
    }

    char peek(){
        
		if(isEmpty()){
            cout << "Stack is empty" << endl;
            return -1;
        }
		else{
            return arr[top];
        }
    }

    bool isEmpty(){
        return (top < 0);
    }

    bool isFull(){
        return (top >= MAX - 1);
    }
    
    int count(){
        return top + 1;
    }
};

int precedence(char o){
	
	if(o == '*' || o == '/'){
		return 2;
	}
	else if(o == '+' || o == '-'){
		return 1;
	}
	else{
		return -1;
	}
	
}

string reverse(string infix){
	string reverse = "";

	for(int i=infix.length()-1; i>=0; i--){
		if(infix[i] == ')'){
			reverse += '(';
 		}
 		else if(infix[i] == '('){
			reverse += ')';
 		}
 		else{
			reverse += infix[i];
 		}
	}
	return reverse;
}

string infix_to_postfix(string infix){
	
	Stack postfix;
	string result = "";
	
	for(int i=0; i<infix.length(); i++){
		if((infix[i] >= 'a' && infix[i] <= 'z') || (infix[i] >= 'A' && infix[i] <= 'Z')){
			result += infix[i];
		}
		else if(infix[i] == '('){
			postfix.push(infix[i]);
			result += infix[i];
		}
		else if(infix[i] == ')'){
				while( !postfix.isEmpty() && postfix.peek() != '(' ){
					result += postfix.pop();
				}
				result += ')';
				postfix.pop();
		}
		else{
			while( !postfix.isEmpty() && precedence(postfix.peek()) > precedence(infix[i]) ){
				result += postfix.pop();
			}
			postfix.push(infix[i]);
		}
	}
	
	while(!postfix.isEmpty()){
		result += postfix.peek();
		postfix.pop();
	}
	
	return result;
}

string infix_to_prefix(string infix){
	string result = reverse(infix);
	
	string postfix = infix_to_postfix(result);

    string prefix = reverse(postfix);
    
    return prefix;
	
}


int main(){

	string infix = "(a-b/c)*(a/k-l)";
	
	cout << "Expression is: " << infix << endl << endl;
	
	string postfix = infix_to_postfix(infix);
	
	cout << "Infix to postfix is: " << postfix << endl << endl;
	
	string prefix = infix_to_prefix(infix);
	
	cout << "Infix to prefix is: " << prefix << endl;
	
	return 0;
}
