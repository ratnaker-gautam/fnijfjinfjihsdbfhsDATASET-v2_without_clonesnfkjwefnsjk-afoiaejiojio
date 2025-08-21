//GEMINI-pro DATASET v1.0 Category: Sorting ; Style: modular
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Function to compare two strings
int compareStrings(const void *a, const void *b) {
    return strcmp(*(const char **)a, *(const char **)b);
}

// Function to print an array of strings
void printStrings(const char **arr, size_t size) {
    for (size_t i = 0; i < size; i++) {
        printf("%s ", arr[i]);
    }
    printf("\n");
}

// Function to sort an array of strings
void sortStrings(char **arr, size_t size) {
    qsort(arr, size, sizeof(char *), compareStrings);
}

// Function to get an array of strings from a file
char **getStringsFromFile(const char *filename, size_t *size) {
    FILE *file = fopen(filename, "r");
    if (file == NULL) {
        perror("fopen");
        return NULL;
    }

    // Get the number of lines in the file
    size_t count = 0;
    char buffer[1024];
    while (fgets(buffer, sizeof(buffer), file) != NULL) {
        count++;
    }

    // Allocate memory for the array of strings
    char **arr = malloc(count * sizeof(char *));
    if (arr == NULL) {
        perror("malloc");
        fclose(file);
        return NULL;
    }

    // Read the lines from the file and store them in the array
    fseek(file, 0, SEEK_SET);
    size_t i = 0;
    while (fgets(buffer, sizeof(buffer), file) != NULL) {
        // Remove the newline character from the end of the string
        buffer[strcspn(buffer, "\n")] = '\0';

        // Allocate memory for the string and copy it into the array
        arr[i] = malloc(strlen(buffer) + 1);
        if (arr[i] == NULL) {
            perror("malloc");
            fclose(file);
            for (size_t j = 0; j < i; j++) {
                free(arr[j]);
            }
            free(arr);
            return NULL;
        }
        strcpy(arr[i], buffer);

        i++;
    }

    // Close the file
    fclose(file);

    // Set the size of the array
    *size = count;

    return arr;
}

// Function to free an array of strings
void freeStrings(char **arr, size_t size) {
    for (size_t i = 0; i < size; i++) {
        free(arr[i]);
    }
    free(arr);
}

int main() {
    // Get the array of strings from the file
    char **arr;
    size_t size;
    if ((arr = getStringsFromFile("strings.txt", &size)) == NULL) {
        return EXIT_FAILURE;
    }

    // Print the unsorted array of strings
    printf("Unsorted array of strings:\n");
    printStrings(arr, size);

    // Sort the array of strings
    sortStrings(arr, size);

    // Print the sorted array of strings
    printf("Sorted array of strings:\n");
    printStrings(arr, size);

    // Free the array of strings
    freeStrings(arr, size);

    return EXIT_SUCCESS;
}