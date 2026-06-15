#include <iostream>
#include <conio.h>
using namespace std;

#define MAX 5 

class Stack{

	public:
	    
	int arr[MAX];  
    int top;       

    Stack(){
		top = -1;
	}

    void push(int value){
        
		if(isFull()){
            cout << "Stack Overflow" << endl;
        } 
		else{
            arr[++top] = value;
            cout << value << " pushed into stack" << endl;
        }
    }

    void pop(){
        
		if(isEmpty()){
            cout << "Stack Underflow" << endl;
        } 
		else{
            cout << arr[top--] << " popped from stack" << endl;
        }
    }

    int peek(){
        
		if(isEmpty()){
            cout << "Stack is empty" << endl;
            return -1;
        } 
		else{
            return arr[top];
        }
    }

    void change(int pos, int value){
        
		if(pos <= 0 || pos > top + 1){
            cout << "Invalid position" << endl;
        } 
		else{
            arr[pos - 1] = value;
            cout << "Value at position " << pos << " changed to " << value << endl;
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

    void display(){
        
		if(isEmpty()){
            cout << "Stack is empty" << endl;
        } 
		else{
            
			cout << "Stack elements are: ";
            for(int i = 0; i <= top; i++){
                cout << arr[i] << " ";
            }
            cout << endl;
        }
    }
};

int main(){
   
    Stack s;
    int choice, position, value;

    do{
        cout << "Select an operation: \n";
        cout << "1. Push\n";
        cout << "2. Pop\n";
        cout << "3. Peek\n";
        cout << "4. IsEmpty\n";
        cout << "5. IsFull\n";
        cout << "6. Change\n";
        cout << "7. Count\n";
        cout << "8. Display\n";
        cout << "0. Exit\n";
        cout << "Enter your choice: ";
        cin >> choice;
        
        cout << endl;

        switch(choice){
            case 1:
                cout << "Enter value to push: ";
                cin >> value;
                s.push(value);
                break;
                
            case 2:
                s.pop();
                break;
                
            case 3:
                cout << "Top element is: " << s.peek() << endl;
                break;
                
            case 4:
                if(s.isEmpty())
                    cout << "Stack is empty" << endl;
                else
                    cout << "Stack is not empty" << endl;
                break;
                
            case 5:
                if(s.isFull())
                    cout << "Stack is full" << endl;
                else
                    cout << "Stack is not full" << endl;
                break;
                
            case 6:
                cout << "Enter position to change (1-based): ";
                cin >> position;
                cout << "Enter new value: ";
                cin >> value;
                s.change(position, value);
                break;
                
            case 7:
                cout << "Number of elements in the stack: " << s.count() << endl;
                break;
                
            case 8:
                s.display();
                break;
                
            case 0:
                cout << "Exiting..." << endl;
                break;
                
            default:
                cout << "Invalid choice" << endl;
        }
        
        getch();
        system("cls");
        
    }while(choice != 0);

    return 0;
}
