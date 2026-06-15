#include <iostream>
#include <string>

using namespace std;

#define MAX 100

class Stack{
    string arr[MAX];  
    int top;       

public:
    Stack(){
        top = -1;
    }

    void push(string value){
        if(top >= MAX - 1){
            cout << "Stack Overflow" << endl;
        } 
        else{
            arr[++top] = value;
        }
    }

    string pop(){
        if(top < 0){
            cout << "Stack Underflow" << endl;
            return "";
        } 
        else{
            return arr[top--];
        }
    }

    string peek(){
        if(top < 0){
            cout << "Stack is empty" << endl;
            return "";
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

string postfix_to_infix(string postfix){
    Stack infix;
    string result = "";
    
    for(int i=0; i<postfix.length(); i++){
        if((postfix[i] >= 'a' && postfix[i] <= 'z') || (postfix[i] >= 'A' && postfix[i] <= 'Z')){
            infix.push(string(1, postfix[i]));
        }
        else{
            string op2 = infix.pop();
            string op1 = infix.pop();
            string temp = "(" + op1 + postfix[i] + op2 + ")";
            infix.push(temp);
        }
    }
    
    return infix.pop();
}

int main(){

    string postfix = "abc/-ak/l-*";
    
    cout << "Postfix expression is: " << postfix << endl;
    
    string infix = postfix_to_infix(postfix);
    
    cout << "Postfix to infix is: " << infix << endl;
    
    return 0;
}
