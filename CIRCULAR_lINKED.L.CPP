#include<iostream>
#include<stdlib.h>
using namespace std;

struct Node {
    int data;
    Node* next;
};

  Node* List = NULL; 
//insert
void insert(int value) {
    Node* temp = (Node*)malloc(sizeof(Node));
    temp->data = value;

    if (List == NULL) {
        List = temp;
        temp->next = List; // Points to itself
    } else {
        Node* curr = List;
        while (curr->next != List) {
            curr = curr->next;
        }
        curr->next = temp;
        temp->next = List; // Maintain the circle
    }
}
//display
void display() {
    if (List == NULL) {
        cout << "List is empty" << endl;
        return;
    }
    Node* curr = List;
    do {
        cout << curr->data << " -> ";
        curr = curr->next;
    } while (curr != List);
         cout << "(Head)" << endl;
}
//search
int Search(int value) {
    if (List == NULL) return -1;

      Node* curr = List;
    int position = 1;
    do {
        if (curr->data == value) return position;
        curr = curr->next;
        position++;
    } while (curr != List);

    return -1;
}
//delete
void Dele(int value) {
    if (List == NULL) return;

    Node *curr = List, *prev = NULL;

    // Case 1: Deleting the Head
    if (curr->data == value) {
        // If there is only one node
        if (curr->next == List) {
            free(curr);
            List = NULL;
            return;
        }
        // Find the last node to update its pointer
          Node* last = List;
        while (last->next != List) {
            last = last->next;
        }
        List = List->next;
        last->next = List;
        free(curr);
        return;
    }

    // Case 2: Deleting other nodes
    prev = List;
    curr = List->next;
    while (curr != List) {
        if (curr->data == value) {
            prev->next = curr->next;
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
                if (result != -1) cout << "Found at position " << result << endl;
                else cout << "Value not found" << endl;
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
    return 0;
}
