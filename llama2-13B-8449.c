//LLAMA2-13B DATASET v1.0 Category: Arithmetic ; Style: satisfied
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_LENGTH 100
#define MIN_VALUE -100
#define MAX_VALUE 100

void print_array(int arr[], int size);
int get_random_number(void);

int main(void) {
    int arr[MAX_LENGTH] = {0};
    int i, j, k, random_number;

    // Initialize the array with random numbers
    for (i = 0; i < MAX_LENGTH; i++) {
        random_number = get_random_number();
        arr[i] = random_number % 2 == 0 ? MIN_VALUE : MAX_VALUE;
    }

    // Print the array
    print_array(arr, MAX_LENGTH);

    // Shuffle the array
    for (i = 0; i < MAX_LENGTH; i++) {
        j = get_random_number() % MAX_LENGTH;
        k = arr[j];
        arr[j] = arr[i];
        arr[i] = k;
    }

    // Print the shuffled array
    print_array(arr, MAX_LENGTH);

    return 0;
}

void print_array(int arr[], int size) {
    int i;

    printf("Array: ");
    for (i = 0; i < size; i++) {
        printf("%d ", arr[i]);
    }
    printf("\n");
}

int get_random_number(void) {
    return (rand() % 200) + 1;
}