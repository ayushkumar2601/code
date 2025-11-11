#include <stdio.h>
#include <stdlib.h>

#define MAX 5

int queue[MAX];
int front = -1;
int rear = -1;

// Enqueue operation
void enqueue(int value) {
    // Check if queue is full
    if ((front == 0 && rear == MAX - 1) || (front == rear + 1)) {
        printf("Queue Overflow! Cannot insert %d\n", value);
        return;
    }

    // First element insertion
    if (front == -1) {
        front = rear = 0;
    }
    // Rear is at last position, wrap around
    else if (rear == MAX - 1 && front != 0) {
        rear = 0;
    }
    else {
        rear++;
    }

    queue[rear] = value;
    printf("%d inserted into queue\n", value);
}

// Dequeue operation
void dequeue() {
    if (front == -1) {
        printf("Queue Underflow! Queue is empty.\n");
        return;
    }

    printf("%d deleted from queue\n", queue[front]);

    // Queue becomes empty after deletion
    if (front == rear) {
        front = rear = -1;
    }
    // Front is at last position, wrap around
    else if (front == MAX - 1) {
        front = 0;
    }
    else {
        front++;
    }
}

// Display operation
void display() {
    if (front == -1) {
        printf("Queue is empty.\n");
        return;
    }

    printf("Queue elements (front → rear): ");
    if (rear >= front) {
        for (int i = front; i <= rear; i++)
            printf("%d ", queue[i]);
    } else {
        for (int i = front; i < MAX; i++)
            printf("%d ", queue[i]);
        for (int i = 0; i <= rear; i++)
            printf("%d ", queue[i]);
    }
    printf("\n");
}

// Peek operation
void peek() {
    if (front == -1)
        printf("Queue is empty.\n");
    else
        printf("Front element is %d\n", queue[front]);
}

int main() {
    int choice, value;

    while (1) {
        printf("\n\n--- Circular Queue Menu ---\n");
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
