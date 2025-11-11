#include <stdio.h>
#include <stdlib.h>

// Structure for a node
struct Node {
    int data;
    struct Node* next;
};

struct Node* front = NULL;
struct Node* rear = NULL;

// Function to insert (enqueue) an element
void enqueue(int value) {
    struct Node* newNode = (struct Node*)malloc(sizeof(struct Node));
    if (newNode == NULL) {
        printf("Memory not allocated! Overflow condition.\n");
        return;
    }

    newNode->data = value;
    newNode->next = NULL;

    // If queue is empty
    if (front == NULL) {
        front = rear = newNode;
        rear->next = front; // make it circular
    } else {
        rear->next = newNode;
        rear = newNode;
        rear->next = front; // connect back to front
    }

    printf("%d enqueued into circular queue\n", value);
}

// Function to delete (dequeue) an element
void dequeue() {
    if (front == NULL) {
        printf("Queue Underflow! Queue is empty.\n");
        return;
    }

    struct Node* temp = front;

    // Only one element in the queue
    if (front == rear) {
        printf("%d dequeued from circular queue\n", front->data);
        front = rear = NULL;
    } else {
        printf("%d dequeued from circular queue\n", front->data);
        front = front->next;
        rear->next = front; // maintain circular link
    }

    free(temp);
}

// Function to view the front element
void peek() {
    if (front == NULL) {
        printf("Queue is empty.\n");
        return;
    }

    printf("Front element is %d\n", front->data);
}

// Function to display the queue
void display() {
    if (front == NULL) {
        printf("Queue is empty.\n");
        return;
    }

    struct Node* temp = front;
    printf("Circular Queue elements: ");
    do {
        printf("%d ", temp->data);
        temp = temp->next;
    } while (temp != front);
    printf("\n");
}

// Main function
int main() {
    int choice, value;

    while (1) {
        printf("\n\n--- Circular Queue (Linked List Implementation) ---\n");
        printf("1. Enqueue\n2. Dequeue\n3. Peek\n4. Display\n5. Exit\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                printf("Enter value to enqueue: ");
                scanf("%d", &value);
                enqueue(value);
                break;

            case 2:
                dequeue();
                break;

            case 3:
                peek();
                break;

            case 4:
                display();
                break;

            case 5:
                exit(0);

            default:
                printf("Invalid choice! Try again.\n");
        }
    }

    return 0;
}
