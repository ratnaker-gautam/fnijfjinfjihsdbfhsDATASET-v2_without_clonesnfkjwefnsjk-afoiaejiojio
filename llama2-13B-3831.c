//LLAMA2-13B DATASET v1.0 Category: Sorting ; Style: configurable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_ARRAY_SIZE 100
#define SORT_DIRECTION 1

typedef struct {
    int value;
    char name[20];
} sort_record_t;

void sort_array(sort_record_t arr[], int num_elements, int direction) {
    int i, j, min_idx, temp;

    if (direction == 1) {
        // ascending sort
        for (i = 0; i < num_elements - 1; i++) {
            min_idx = i;
            for (j = i + 1; j < num_elements; j++) {
                if (arr[j].value < arr[min_idx].value) {
                    min_idx = j;
                }
            }
            temp = arr[i].value;
            arr[i].value = arr[min_idx].value;
            arr[min_idx].value = temp;
        }
    } else {
        // descending sort
        for (i = num_elements - 1; i > 0; i--) {
            min_idx = i;
            for (j = i - 1; j >= 0; j--) {
                if (arr[j].value < arr[min_idx].value) {
                    min_idx = j;
                }
            }
            temp = arr[i].value;
            arr[i].value = arr[min_idx].value;
            arr[min_idx].value = temp;
        }
    }
}

int main() {
    sort_record_t arr[MAX_ARRAY_SIZE] = {
        {5, "apple"},
        {3, "banana"},
        {2, "cherry"},
        {7, "date"},
        {1, "grape"},
        {4, "orange"},
        {6, "pear"},
        {8, "strawberry"},
        {9, "watermelon"}
    };
    int num_elements = sizeof(arr) / sizeof(arr[0]);

    // sort the array in ascending order
    sort_array(arr, num_elements, SORT_DIRECTION);

    // print the sorted array
    for (int i = 0; i < num_elements; i++) {
        printf("%d. %s\n", arr[i].value, arr[i].name);
    }

    return 0;
}