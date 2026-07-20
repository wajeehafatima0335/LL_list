#include <iostream>
#include <stdlib.h>
using namespace std;

struct Node {
    int data;
    Node* next;
    Node* prev;
};

Node* head = NULL;
Node* tail = NULL;

// Insert at tail
void insert(int value) {
    Node* temp = (Node*)malloc(sizeof(Node));
    temp->data = value;
    temp->next = NULL;
    temp->prev = NULL;
                             //i want to insert 10
    if (head == NULL) {   //“Is the list empty? YES, so this is the first node ever
        head = tail = temp;
    } else {
        tail->next = temp;   //“Old tail should point forward to new node
        temp->prev = tail;  //“New node should point BACK to old tail”
        tail = temp;       //“Move tail pointer to the new last node
    }
}
//insert at head
void insertAtHead(int value){
	Node* temp = (Node*)malloc(sizeof(Node));
	temp->data = value;
	temp->next = NULL;
	temp->prev = NULL;
	// Case 1: Empty list
	if(head == NULL){
		head = tail = temp;
	}
	//case 2: List already has nodes
	else{
		temp->next = head;
		head->prev = temp;
		head = temp;
	}
}

// Display forward
void display() {
    if (head == NULL) {
        cout << "List is empty" << endl;
        return;
    }

    Node* curr = head;
    while (curr != NULL) {
        cout << curr->data << " <-> ";
        curr = curr->next;
    }
    cout << "NULL" << endl;
}

// Search value
int Search(int value) {
    Node* curr = head;
    int position = 1;

    while (curr != NULL) {
        if (curr->data == value)
            return position;
        curr = curr->next;
        position++;
    }
    return -1;
}

// Delete node
void Dele(int value) {
    if (head == NULL) return;

    Node* curr = head;

    while (curr != NULL) {
        if (curr->data == value) {

            // Only one node
            if (head == tail) {
                free(curr);
                head = tail = NULL;
                return;
            }

            // Delete head
            if (curr == head) {
                head = head->next;
                head->prev = NULL;
            }
            // Delete tail
            else if (curr == tail) {
                tail = tail->prev;
                tail->next = NULL;
            }
            // Delete middle node
            else {
                curr->prev->next = curr->next;
                curr->next->prev = curr->prev;
            }

            free(curr);
            return;
        }
        curr = curr->next;
    }

    cout << "Value not found." << endl;
}

int main() {
    int choice;
    cout << "1: Insert | 2: Search | 3: Delete | 4: Display | 5: Exit" << endl;

    while (true) {
        cout << "\nEnter choice: ";
        cin >> choice;

        switch (choice) {
            case 1: {
                int value;
                cout << "Insert value: ";
                cin >> value;
                insert(value);
                break;
            }
            case 2: {
                int key;
                cout << "Search target: ";
                cin >> key;
                int result = Search(key);
                if (result != -1)
                    cout << "Found at position " << result << endl;
                else
                    cout << "Value not found" << endl;
                break;
            }
            case 3: {
                int key;
                cout << "Delete value: ";
                cin >> key;
                Dele(key);
                break;
            }
            case 4:
                display();
                break;
            case 5:
                return 0;
            default:
                cout << "Invalid choice!" << endl;
        }
    }
}

