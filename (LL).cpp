#include <iostream>
#include <stdlib.h>
using namespace std;

struct Node {
    int data;
    Node* next;
};

Node* head = NULL;
Node* tail = NULL;

// Insert at tail
void insert(int value) {

    Node* temp = (Node*)malloc(sizeof(Node));
    temp->data = value;
    temp->next = NULL;

    if (head == NULL) {
        head = tail = temp;
    } else {
        tail->next = temp;
        tail = temp;
    }
}

// Display list
void display() {
    if (head == NULL) {
        cout << "List is empty" << endl;
        return;
    }

    Node* curr = head;

    while (curr != NULL) {
        cout << curr->data << " -> ";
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

    Node *curr = head; 
	Node *prev = NULL;
	while (curr != NULL) {
        if (curr->data == value) {

            // Only one node
            if (head == tail) {
                free(curr);
                head = tail = NULL;
                return;
            }

            // Deleting head
            if (curr == head) {
                head = head->next;
            }

            // Deleting tail
            else if (curr == tail) {
                tail = prev;
                prev->next = NULL;
            }

            // Deleting middle node
            else {
                prev->next = curr->next;
            }

            free(curr);
            return;
        }

        prev = curr;
        curr = curr->next;
    }

    cout << "Value not found." << endl;
}

int main() {

    int yourChoice;

    cout << "1: Insert | 2: Search | 3: Delete | 4: Display | 5: Exit" << endl;

    while (true) {

        cout << "\nEnter choice: ";
        cin >> yourChoice;

        switch (yourChoice) {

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

