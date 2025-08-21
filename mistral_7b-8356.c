//MISTRAL-7B DATASET v1.0 Category: Searching algorithm ; Style: Linus Torvalds
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <fcntl.h>

#define MAX_ARRAY_SIZE 100000
#define SEARCH_VALUE 42

int main() {
    int array[MAX_ARRAY_SIZE];
    int i, len, found = 0;

    printf("Initializing array...\n");

    // Initialize array with random values
    for (i = 0; i < MAX_ARRAY_SIZE; i++) {
        array[i] = rand() % 100;
        printf("array[%d] = %d\n", i, array[i]);
    }

    // Save array to a file for later use
    printf("Saving array to file 'array.dat'...\n");

    FILE *fp = fopen("array.dat", "wb");
    if (fp == NULL) {
        perror("Error opening file");
        return 1;
    }

    fwrite(array, sizeof(int), MAX_ARRAY_SIZE, fp);
    fclose(fp);

    printf("Array initialization complete.\n");
    printf("Searching for value %d...\n", SEARCH_VALUE);

    // Read array from file
    printf("Reading array from file 'array.dat'...\n");

    fp = fopen("array.dat", "rb");
    if (fp == NULL) {
        perror("Error opening file");
        return 1;
    }

    fread(array, sizeof(int), MAX_ARRAY_SIZE, fp);
    fclose(fp);

    len = sizeof(array) / sizeof(array[0]);

    for (i = 0; i < len; i++) {
        if (array[i] == SEARCH_VALUE) {
            found = 1;
            printf("Value %d found at index %d.\n", SEARCH_VALUE, i);
            break;
        }
    }

    if (!found) {
        printf("Value %d not found.\n", SEARCH_VALUE);
    }

    return 0;
}