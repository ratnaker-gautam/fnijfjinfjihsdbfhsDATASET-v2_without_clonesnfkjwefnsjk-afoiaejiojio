//LLAMA2-13B DATASET v1.0 Category: Log analysis ; Style: relaxed
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <math.h>
#include <float.h>
#include <limits.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/wait.h>
#include <pthread.h>
#include <semaphore.h>

#define MAX_STR_LEN 1024
#define MAX_ARRAY_LEN 100

typedef struct {
    int num_of_elems;
    int elems[MAX_ARRAY_LEN];
} array_t;

void init_array(array_t *arr) {
    arr->num_of_elems = 0;
}

void add_element(array_t *arr, int element) {
    if (arr->num_of_elems >= MAX_ARRAY_LEN) {
        printf("Array is full, cannot add more elements!\n");
        return;
    }
    arr->elems[arr->num_of_elems] = element;
    arr->num_of_elems++;
}

int get_element(array_t *arr, int index) {
    if (index >= arr->num_of_elems || index < 0) {
        printf("Invalid index\n");
        return -1;
    }
    return arr->elems[index];
}

int main() {
    array_t arr;
    init_array(&arr);

    // Add some elements
    add_element(&arr, 1);
    add_element(&arr, 2);
    add_element(&arr, 3);
    add_element(&arr, 4);
    add_element(&arr, 5);

    // Get some elements
    int element1 = get_element(&arr, 1);
    int element2 = get_element(&arr, 2);
    int element3 = get_element(&arr, 3);
    int element4 = get_element(&arr, 4);
    int element5 = get_element(&arr, 5);

    // Print the elements
    printf("Elements: ");
    for (int i = 0; i < arr.num_of_elems; i++) {
        printf("%d ", arr.elems[i]);
    }
    printf("\n");

    // Wait for a second and then print the elements again
    sleep(1);
    printf("Elements after 1 second: ");
    for (int i = 0; i < arr.num_of_elems; i++) {
        printf("%d ", arr.elems[i]);
    }
    printf("\n");

    return 0;
}