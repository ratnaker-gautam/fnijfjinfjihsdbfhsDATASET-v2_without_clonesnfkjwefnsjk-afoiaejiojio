//GEMINI-pro DATASET v1.0 Category: Sorting ; Style: Cyberpunk
// Cyberpunk Sorting: Augmenting Your Data with Nanotech Precision

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Define our cybernetic sorting algorithms
int neonQuickSort(int* data, int low, int high);
int chromeMergeSort(int* data, int low, int high);
int bioBubbleSort(int* data, int size);

// An array of neon-clad hackers
int main() {
    int data[] = {15, 33, 1, 2, 9, 12, 5, 8, 4, 7};
    int size = sizeof(data) / sizeof(data[0]);

    // Choose your sorting algorithm
    printf("Choose a sorting algorithm:\n");
    printf("1. Neon QuickSort (for swift and precise operations)\n");
    printf("2. Chrome MergeSort (for seamless and efficient integration)\n");
    printf("3. Bio BubbleSort (for organic and self-correcting operations)\n");
    
    int choice;
    scanf("%d", &choice);

    // Augment our data with the chosen algorithm
    int* sortedData;
    switch (choice) {
        case 1:
            sortedData = neonQuickSort(data, 0, size - 1);
            break;
        case 2:
            sortedData = chromeMergeSort(data, 0, size - 1);
            break;
        case 3:
            sortedData = bioBubbleSort(data, size);
            break;
        default:
            printf("Invalid choice. Defaulting to Neon QuickSort.\n");
            sortedData = neonQuickSort(data, 0, size - 1);
            break;
    }

    // Display the sorted results on our neon-lit screen
    printf("Sorted Data:");
    for (int i = 0; i < size; i++) {
        printf(" [%d]", sortedData[i]);
    }
    printf("\n");

    // Release our augmented memory
    free(sortedData);

    // End transmission.
    return 0;
}

// Neon QuickSort: The lightning-fast, divide-and-conquer approach
int neonQuickSort(int* data, int low, int high) {
    if (low < high) {
        int partitionIndex = neonQuickSortPartition(data, low, high);
        neonQuickSort(data, low, partitionIndex - 1);
        neonQuickSort(data, partitionIndex + 1, high);
    }
}

// Neon QuickSort Partition: The pivot-selecting, data-dividing operation
int neonQuickSortPartition(int* data, int low, int high) {
    int pivot = data[high];
    int i = low - 1;
    for (int j = low; j < high; j++) {
        if (data[j] < pivot) {
            i++;
            int temp = data[i];
            data[i] = data[j];
            data[j] = temp;
        }
    }
    int temp = data[i + 1];
    data[i + 1] = data[high];
    data[high] = temp;
    return i + 1;
}

// Chrome MergeSort: The seamless, data-combining approach
int chromeMergeSort(int* data, int low, int high) {
    if (low < high) {
        int mid = (low + high) / 2;
        chromeMergeSort(data, low, mid);
        chromeMergeSort(data, mid + 1, high);
        chromeMerge(data, low, mid, high);
    }
}

// Chrome Merge: The data-fusing, order-preserving operation
void chromeMerge(int* data, int low, int mid, int high) {
    int* temp = malloc((high - low + 1) * sizeof(int));
    int i = low, j = mid + 1, k = 0;
    while (i <= mid && j <= high) {
        if (data[i] <= data[j]) {
            temp[k++] = data[i++];
        } else {
            temp[k++] = data[j++];
        }
    }
    while (i <= mid) {
        temp[k++] = data[i++];
    }
    while (j <= high) {
        temp[k++] = data[j++];
    }
    memcpy(data + low, temp, (high - low + 1) * sizeof(int));
    free(temp);
}

// Bio BubbleSort: The self-correcting, organic approach
int bioBubbleSort(int* data, int size) {
    int swapped = 1;
    while (swapped) {
        swapped = 0;
        for (int i = 1; i < size; i++) {
            if (data[i - 1] > data[i]) {
                int temp = data[i - 1];
                data[i - 1] = data[i];
                data[i] = temp;
                swapped = 1;
            }
        }
    }
}