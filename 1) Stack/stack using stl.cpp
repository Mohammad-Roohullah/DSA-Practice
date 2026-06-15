#include <iostream>
#include <stack>
using namespace std;

int main() {
    // Create a stack of integers
    stack<int> s;

    // Pushing elements onto the stack
    s.push(10);
    s.push(20);
    s.push(30);

    // Display the top element of the stack
    cout << "Top element: " << s.top() << endl;

    // Removing elements from the stack (pop)
    s.pop();
    cout << "Top element after pop: " << s.top() << endl;

    // Checking if the stack is empty
    if (s.empty()) {
        cout << "Stack is empty." << endl;
    } else {
        cout << "Stack is not empty." << endl;
    }

    // Display size of the stack
    cout << "Stack size: " << s.size() << endl;

    return 0;
}
