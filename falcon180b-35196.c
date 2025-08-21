//Falcon-180B DATASET v1.0 Category: Educational ; Style: high level of detail
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_SIZE 100
#define MAX_TRIES 10

// Function to generate a random number between min and max (inclusive)
int rand_int(int min, int max) {
    return rand() % (max - min + 1) + min;
}

// Function to generate a random string of length n
char* rand_string(int n) {
    char* str = malloc(n + 1);
    for (int i = 0; i < n; i++) {
        str[i] = rand() % 26 + 'a'; // generate a lowercase letter
    }
    str[n] = '\0'; // null-terminate the string
    return str;
}

// Function to shuffle an array
void shuffle(int arr[], int n) {
    for (int i = 0; i < n; i++) {
        int j = rand_int(0, n - 1);
        int temp = arr[i];
        arr[i] = arr[j];
        arr[j] = temp;
    }
}

// Function to sort an array using bubble sort
void bubble_sort(int arr[], int n) {
    for (int i = 0; i < n - 1; i++) {
        for (int j = 0; j < n - i - 1; j++) {
            if (arr[j] > arr[j + 1]) {
                int temp = arr[j];
                arr[j] = arr[j + 1];
                arr[j + 1] = temp;
            }
        }
    }
}

// Function to print an array
void print_array(int arr[], int n) {
    for (int i = 0; i < n; i++) {
        printf("%d ", arr[i]);
    }
    printf("\n");
}

int main() {
    srand(time(NULL)); // seed the random number generator with current time

    int n = rand_int(1, MAX_SIZE); // generate a random array size between 1 and 100
    int arr[n]; // declare an array of size n

    for (int i = 0; i < n; i++) {
        arr[i] = rand_int(1, MAX_TRIES); // fill the array with random integers between 1 and 10
    }

    printf("Unsorted array:\n");
    print_array(arr, n);

    shuffle(arr, n); // shuffle the array

    printf("Shuffled array:\n");
    print_array(arr, n);

    bubble_sort(arr, n); // sort the array using bubble sort

    printf("Sorted array:\n");
    print_array(arr, n);

    return 0;
}