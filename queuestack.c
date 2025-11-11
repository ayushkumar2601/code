#include <stdio.h>
#include <stdlib.h>

#define MAX 10

int stack1[MAX], stack2[MAX];
int top1 = -1, top2 = -1;

// Stack operations
void push1(int value) {
    if (top1 == MAX - 1)
        printf("Stack Overflow on Stack1!\n");
    else
        stack1[++top1] = value;
}

void push2(int value) {
    if (top2 == MAX - 1)
        printf("Stack Overflow on Stack2!\n");
    else
        stack2[++top2] = value;
}

int pop1() {
    if (top1 == -1) {
        printf("Stack Underflow on Stack1!\n");
        return -1;
    }
    return stack1[top1--];
}

int pop2() {
    if (top2 == -1) {
        printf("Stack Underflow on Stack2!\n");
        return -1;
    }
    return stack2[top2--];
}

int isEmpty1() {
    return (top1 == -1);
}

int isEmpty2() {
    return (top2 == -1);
}

// Queue operations
void enqueue(int value) {
    push1(value);
    printf("%d enqueued to queue\n", value);
}

void dequeue() {
    int value;

    if (isEmpty1() && isEmpty2()) {
        printf("Queue Underflow! Queue is empty.\n");
        return;
    }

    // If stack2 is empty, move all elements from stack1 to stack2
    if (isEmpty2()) {
        while (!isEmpty1()) {
            value = pop1();
            push2(value);
        }
    }

    value = pop2();
    printf("%d dequeued from queue\n", value);
}

void display() {
    if (isEmpty1() && isEmpty2()) {
        printf("Queue is empty.\n");
        return;
    }

    printf("Queue elements (front → rear): ");
    // Print elements in stack2 (top to bottom)
    for (int i = top2; i >= 0; i--)
        printf("%d ", stack2[i]);
    // Print elements in stack1 (bottom to top)
    for (int i = 0; i <= top1; i++)
        printf("%d ", stack1[i]);
    printf("\n");
}

// Main function
int main() {
    int choice, value;

    while (1) {
        printf("\n\n--- Queue Using Two Stacks ---\n");
        printf("1. Enqueue\n2. Dequeue\n3. Display\n4. Exit\n");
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
                display();
                break;

            case 4:
                exit(0);

            default:
                printf("Invalid choice! Try again.\n");
        }
    }

    return 0;
}
