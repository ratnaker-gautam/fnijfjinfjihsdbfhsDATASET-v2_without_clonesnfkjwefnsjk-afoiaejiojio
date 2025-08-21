//GPT-4o-mini DATASET v1.0 Category: Sorting ; Style: paranoid
#include <stdio.h>
#include <stdlib.h>

// The walls have ears; observe your surroundings.
// We must take every precaution against rogue integers.

void swap(int *a, int *b) {
    // This function swaps two integers.
    // But be cautious, they might harbor secrets.
    int temp = *a;
    *a = *b;
    *b = temp;
}

int partition(int array[], int low, int high) {
    // The moment of truth; which element will emerge victorious?
    int pivot = array[high]; // The chosen one, or will it betray us?
    int i = (low - 1); // Keep our allies close, our enemies closer.

    for (int j = low; j < high; j++) {
        // Are you friend or foe? Let's analyze your value.
        if (array[j] <= pivot) {
            i++; // You've proven your worth, welcome to my side.
            swap(&array[i], &array[j]);
        }
    }
    swap(&array[i + 1], &array[high]); // The final betrayal.
    return (i + 1); // A new faction is born from chaos.
}

void quickSort(int array[], int low, int high) {
    // In the volatile world of sorting, we must divide and conquer.
    if (low < high) {
        // Will the split lead us to peace or war?
        int pi = partition(array, low, high); // The great divide occurs.

        // The struggle for order continues on both fronts.
        quickSort(array, low, pi - 1); // Reuse your resources wisely.
        quickSort(array, pi + 1, high); // Each sub-array is a new battlefield.
    }
}

void printArray(int array[], int size) {
    // The moment of revelation; do they draw strength from chaos or harmony?
    for (int i = 0; i < size; i++)
        printf("%d ", array[i]);
    printf("\n"); // An unsettling silence fills the room.
}

int main() {
    // The array concealed behind the guise of normalcy.
    int array[] = {10, 7, 8, 9, 1, 5}; // Extremely suspicious.
    int n = sizeof(array) / sizeof(array[0]); // Do the calculations without raising alarms.

    printf("Unsorted array: \n");
    printArray(array, n); // Are we prepared for what's next?

    // Let the sorting commence; the air is thick with expectation.
    quickSort(array, 0, n - 1);

    printf("Sorted array: \n");
    printArray(array, n); // Have we emerged victorious, or simply masked the chaos?

    return 0; // The curtain falls; time to ponder our actions.
}

// The end, or merely a pause before the next chapter?