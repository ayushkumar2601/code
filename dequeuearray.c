#include <stdio.h>
#include <stdlib.h>

#define MAX 5

int deque[MAX];
int front = -1, rear = -1;

// Function to check if full
int isFull() {
    return ((front == 0 && rear == MAX - 1) || (front == rear + 1));
}

// Function to check if empty
int isEmpty() {
    return (front == -1);
}

// Insert element at front
void insertFront(int value) {
    if (isFull()) {
        printf("Dequeue Overflow! Cannot insert %d\n", value);
        return;
    }

    if (front == -1) { // first element
        front = rear = 0;
    } else if (front == 0) {
        front = MAX - 1;
    } else {
        front--;
    }

    deque[front] = value;
    printf("%d inserted at front\n", value);
}

// Insert element at rear
void insertRear(int value) {
    if (isFull()) {
        printf("Dequeue Overflow! Cannot insert %d\n", value);
        return;
    }

    if (front == -1) { // first element
        front = rear = 0;
    } else if (rear == MAX - 1) {
        rear = 0;
    } else {
        rear++;
    }

    deque[rear] = value;
    printf("%d inserted at rear\n", value);
}

// Delete element from front
void deleteFront() {
    if (isEmpty()) {
        printf("Dequeue Underflow! Cannot delete.\n");
        return;
    }

    printf("%d deleted from front\n", deque[front]);

    if (front == rear) { // only one element
        front = rear = -1;
    } else if (front == MAX - 1) {
        front = 0;
    } else {
        front++;
    }
}

// Delete element from rear
void deleteRear() {
    if (isEmpty()) {
        printf("Dequeue Underflow! Cannot delete.\n");
        return;
    }

    printf("%d deleted from rear\n", deque[rear]);

    if (front == rear) { // only one element
        front = rear = -1;
    } else if (rear == 0) {
        rear = MAX - 1;
    } else {
        rear--;
    }
}

// Display all elements
void display() {
    if (isEmpty()) {
        printf("Dequeue is empty.\n");
        return;
    }

    printf("Dequeue elements: ");
    int i = front;
    while (1) {
        printf("%d ", deque[i]);
        if (i == rear)
            break;
        i = (i + 1) % MAX;
    }
    printf("\n");
}

// Main function
int main() {
    int choice, value;

    while (1) {
        printf("\n\n--- DEQUEUE Menu (Array Implementation) ---\n");
        printf("1. Insert Front\n2. Insert Rear\n3. Delete Front\n4. Delete Rear\n5. Display\n6. Exit\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                printf("Enter value: ");
                scanf("%d", &value);
                insertFront(value);
                break;

            case 2:
                printf("Enter value: ");
                scanf("%d", &value);
                insertRear(value);
                break;

            case 3:
                deleteFront();
                break;

            case 4:
                deleteRear();
                break;

            case 5:
                display();
                break;

            case 6:
                exit(0);

            default:
                printf("Invalid choice! Try again.\n");
        }
    }

    return 0;
}
