#include <stdio.h>
#include <stdlib.h>

// Structure for a node
struct Node {
    int data;
    struct Node* prev;
    struct Node* next;
};

struct Node* head = NULL;

// Create a new node
struct Node* createNode(int value) {
    struct Node* newNode = (struct Node*)malloc(sizeof(struct Node));
    newNode->data = value;
    newNode->prev = newNode->next = NULL;
    return newNode;
}

// Insert node at beginning
void insertAtBeginning(int value) {
    struct Node* newNode = createNode(value);
    if (head == NULL) {
        head = newNode;
        head->next = head;
        head->prev = head;
    } else {
        struct Node* last = head->prev;

        newNode->next = head;
        newNode->prev = last;

        head->prev = newNode;
        last->next = newNode;

        head = newNode;
    }
    printf("%d inserted at beginning.\n", value);
}

// Insert node at end
void insertAtEnd(int value) {
    struct Node* newNode = createNode(value);
    if (head == NULL) {
        head = newNode;
        head->next = head;
        head->prev = head;
    } else {
        struct Node* last = head->prev;

        newNode->next = head;
        newNode->prev = last;

        last->next = newNode;
        head->prev = newNode;
    }
    printf("%d inserted at end.\n", value);
}

// Delete a node by value
void deleteNode(int value) {
    if (head == NULL) {
        printf("List is empty.\n");
        return;
    }

    struct Node* curr = head;
    struct Node* prevNode = NULL;

    // Search node to delete
    do {
        if (curr->data == value)
            break;
        prevNode = curr;
        curr = curr->next;
    } while (curr != head);

    // If not found
    if (curr->data != value) {
        printf("Node with value %d not found.\n", value);
        return;
    }

    // If only one node
    if (curr->next == head && curr->prev == head) {
        head = NULL;
        free(curr);
        printf("%d deleted.\n", value);
        return;
    }

    // If deleting head
    if (curr == head)
        head = head->next;

    curr->prev->next = curr->next;
    curr->next->prev = curr->prev;

    free(curr);
    printf("%d deleted from list.\n", value);
}

// Display forward
void displayForward() {
    if (head == NULL) {
        printf("List is empty.\n");
        return;
    }

    struct Node* temp = head;
    printf("Circular Doubly Linked List (Forward): ");
    do {
        printf("%d <-> ", temp->data);
        temp = temp->next;
    } while (temp != head);
    printf("(back to head)\n");
}

// Display backward
void displayBackward() {
    if (head == NULL) {
        printf("List is empty.\n");
        return;
    }

    struct Node* last = head->prev;
    printf("Circular Doubly Linked List (Backward): ");
    struct Node* temp = last;
    do {
        printf("%d <-> ", temp->data);
        temp = temp->prev;
    } while (temp != last);
    printf("(back to tail)\n");
}

// Count nodes
void countNodes() {
    if (head == NULL) {
        printf("List is empty.\n");
        return;
    }

    int count = 0;
    struct Node* temp = head;
    do {
        count++;
        temp = temp->next;
    } while (temp != head);

    printf("Total nodes: %d\n", count);
}

// Main function
int main() {
    int choice, value;

    while (1) {
        printf("\n--- Circular Doubly Linked List Menu ---\n");
        printf("1. Insert at Beginning\n2. Insert at End\n3. Delete Node\n4. Display Forward\n5. Display Backward\n6. Count Nodes\n7. Exit\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                printf("Enter value: ");
                scanf("%d", &value);
                insertAtBeginning(value);
                break;

            case 2:
                printf("Enter value: ");
                scanf("%d", &value);
                insertAtEnd(value);
                break;

            case 3:
                printf("Enter value to delete: ");
                scanf("%d", &value);
                deleteNode(value);
                break;

            case 4:
                displayForward();
                break;

            case 5:
                displayBackward();
                break;

            case 6:
                countNodes();
                break;

            case 7:
                exit(0);

            default:
                printf("Invalid choice! Try again.\n");
        }
    }

    return 0;
}
