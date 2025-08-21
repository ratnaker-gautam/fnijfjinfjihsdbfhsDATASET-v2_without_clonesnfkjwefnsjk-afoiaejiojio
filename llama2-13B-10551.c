//LLAMA2-13B DATASET v1.0 Category: Game ; Style: scalable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_STRING_LENGTH 1024
#define MAX_ARRAY_SIZE 1000

void print_scalable(const char* message, int count) {
    for (int i = 0; i < count; i++) {
        printf("%s%s", message, (i < count - 1) ? " " : "\n");
    }
}

int main() {
    int array[MAX_ARRAY_SIZE] = {0};
    char string[MAX_STRING_LENGTH];
    int i, j, k;

    // Initialize the array with random values
    for (i = 0; i < MAX_ARRAY_SIZE; i++) {
        array[i] = rand() % 10;
    }

    // Generate a random string of length 100
    for (j = 0; j < 100; j++) {
        string[j] = 'a' + rand() % 26;
    }

    // Print the array and string in a scalable way
    print_scalable("Array: ", MAX_ARRAY_SIZE);
    print_scalable(string, 100);

    // Shuffle the array and string
    for (k = 0; k < MAX_ARRAY_SIZE; k++) {
        int temp = array[k];
        array[k] = array[rand() % MAX_ARRAY_SIZE];
        array[rand() % MAX_ARRAY_SIZE] = temp;
    }

    for (j = 0; j < 100; j++) {
        string[j] = 'a' + rand() % 26;
    }

    // Print the array and string again in a scalable way
    print_scalable("Array: ", MAX_ARRAY_SIZE);
    print_scalable(string, 100);

    return 0;
}