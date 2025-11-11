#include <stdio.h>
#include <stdlib.h>

// Function to swap two numbers
void swap(int *a, int *b) {
    int temp = *a;
    *a = *b;
    *b = temp;
}

// ---------- 1. Bubble Sort ----------
void bubbleSort(int arr[], int n) {
    for (int i = 0; i < n - 1; i++) {
        int swapped = 0;
        for (int j = 0; j < n - i - 1; j++) {
            if (arr[j] > arr[j + 1]) {
                swap(&arr[j], &arr[j + 1]);
                swapped = 1;
            }
        }
        if (!swapped)  // optimization: break if already sorted
            break;
    }
}

// ---------- 2. Cocktail Shaker Sort ----------
void cocktailShakerSort(int arr[], int n) {
    int swapped = 1;
    int start = 0;
    int end = n - 1;

    while (swapped) {
        swapped = 0;

        // Traverse left to right
        for (int i = start; i < end; i++) {
            if (arr[i] > arr[i + 1]) {
                swap(&arr[i], &arr[i + 1]);
                swapped = 1;
            }
        }

        if (!swapped)
            break;

        swapped = 0;
        end--;

        // Traverse right to left
        for (int i = end - 1; i >= start; i--) {
            if (arr[i] > arr[i + 1]) {
                swap(&arr[i], &arr[i + 1]);
                swapped = 1;
            }
        }
        start++;
    }
}

// ---------- 3. Insertion Sort ----------
void insertionSort(int arr[], int n) {
    for (int i = 1; i < n; i++) {
        int key = arr[i];
        int j = i - 1;
        while (j >= 0 && arr[j] > key) {
            arr[j + 1] = arr[j];
            j--;
        }
        arr[j + 1] = key;
    }
}

// ---------- 4. Selection Sort ----------
void selectionSort(int arr[], int n) {
    for (int i = 0; i < n - 1; i++) {
        int minIndex = i;
        for (int j = i + 1; j < n; j++) {
            if (arr[j] < arr[minIndex])
                minIndex = j;
        }
        swap(&arr[i], &arr[minIndex]);
    }
}

// ---------- Utility Functions ----------
void displayArray(int arr[], int n) {
    for (int i = 0; i < n; i++)
        printf("%d ", arr[i]);
    printf("\n");
}

void copyArray(int src[], int dest[], int n) {
    for (int i = 0; i < n; i++)
        dest[i] = src[i];
}

// ---------- Main Menu Driver ----------
int main() {
    int choice, n;
    int arr[100], temp[100];

    printf("Enter number of elements: ");
    scanf("%d", &n);
    printf("Enter %d elements: ", n);
    for (int i = 0; i < n; i++)
        scanf("%d", &arr[i]);

    while (1) {
        printf("\n--- Sorting Algorithms Menu ---\n");
        printf("1. Bubble Sort\n");
        printf("2. Cocktail Shaker Sort\n");
        printf("3. Insertion Sort\n");
        printf("4. Selection Sort\n");
        printf("5. Exit\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);

        copyArray(arr, temp, n);  // reset array before each sort

        switch (choice) {
            case 1:
                bubbleSort(temp, n);
                printf("Sorted using Bubble Sort: ");
                displayArray(temp, n);
                break;

            case 2:
                cocktailShakerSort(temp, n);
                printf("Sorted using Cocktail Shaker Sort: ");
                displayArray(temp, n);
                break;

            case 3:
                insertionSort(temp, n);
                printf("Sorted using Insertion Sort: ");
                displayArray(temp, n);
                break;

            case 4:
                selectionSort(temp, n);
                printf("Sorted using Selection Sort: ");
                displayArray(temp, n);
                break;

            case 5:
                exit(0);

            default:
                printf("Invalid choice! Try again.\n");
        }
    }

    return 0;
}
