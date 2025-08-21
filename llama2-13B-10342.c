//LLAMA2-13B DATASET v1.0 Category: Game ; Style: irregular
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <math.h>

#define MAX_STRING_LENGTH 1024
#define MAX_ARRAY_SIZE 100

void randomize(int arr[MAX_ARRAY_SIZE]);
void printArray(int arr[MAX_ARRAY_SIZE]);
void generateString(char str[MAX_STRING_LENGTH]);

int main() {
    int arr[MAX_ARRAY_SIZE];
    char str[MAX_STRING_LENGTH];

    srand(time(NULL));

    // Initialize the array with some random values
    for (int i = 0; i < MAX_ARRAY_SIZE; i++) {
        arr[i] = rand() % 10;
    }

    // Generate a random string
    generateString(str);

    // Print the array and the string
    printArray(arr);
    printf("Random string: %s\n", str);

    return 0;
}

void randomize(int arr[MAX_ARRAY_SIZE]) {
    for (int i = 0; i < MAX_ARRAY_SIZE; i++) {
        arr[i] = rand() % 10;
    }
}

void printArray(int arr[MAX_ARRAY_SIZE]) {
    for (int i = 0; i < MAX_ARRAY_SIZE; i++) {
        printf("%d ", arr[i]);
    }
    printf("\n");
}

void generateString(char str[MAX_STRING_LENGTH]) {
    for (int i = 0; i < MAX_STRING_LENGTH; i++) {
        str[i] = 'a' + (rand() % 26);
    }
}