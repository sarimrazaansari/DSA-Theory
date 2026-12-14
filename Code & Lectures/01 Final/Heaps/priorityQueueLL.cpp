#include <iostream>
using namespace std;

class Node{
    public:
        int value;
        int priority;
        Node* next;

        Node(int v, int p){
            value=v;
            priority=p;
            next=nullptr;
        }
};

class PriorityQueue{
    Node* head;

    public:
    PriorityQueue(){
        head=nullptr;
    }

    void push(int value, int priority){
        Node* newNode= new Node(value,priority);

        if(head==nullptr || newNode->priority > head->priority){
            newNode->next=head;
            head=newNode;
            return;
        }

        Node* temp= head;

        while (temp->next!=nullptr && temp->next->priority > newNode->priority)
            temp=temp->next;
        
        newNode->next=temp->next;
        temp->next=newNode;
        

    }

    void pop(){
        if(head==nullptr) return;

        Node* temp=head;
        head=head->next;
        delete temp;
    }

    void peek(){
        if(head==nullptr) return;

        cout<<"Peek: "<<head->value<<endl;
    }

};

int main() {
    PriorityQueue priorityQueue;

    // Push elements with priorities
    priorityQueue.push(10, 2);
    priorityQueue.push(20, 1);
    priorityQueue.push(30, 3);

    // Peek and print the element with the highest priority
    priorityQueue.peek();

    // Pop and print the elements with the highest priority
    priorityQueue.pop();
    cout << "Popped an element." << endl;
    priorityQueue.peek();

    priorityQueue.pop();
    cout << "Popped an element." << endl;

    priorityQueue.peek();

    return 0;
}