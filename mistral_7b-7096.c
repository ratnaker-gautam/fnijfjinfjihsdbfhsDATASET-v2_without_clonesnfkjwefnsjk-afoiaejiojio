//MISTRAL-7B DATASET v1.0 Category: Error handling ; Style: minimalist
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_SIZE 10

void error_handler(const char *msg) {
    perror(msg);
    exit(EXIT_FAILURE);
}

int main() {
    char str[MAX_SIZE];
    int num, i;
    FILE *file;

    printf("Enter a string: ");
    fgets(str, sizeof(str), stdin);

    // Error handling scenario 1: Checking for string size
    if (strlen(str) > MAX_SIZE - 1) {
        printf("Error: String size exceeded.\n");
        error_handler("Error reading input");
    }

    num = atoi(str);

    // Error handling scenario 2: Checking for valid integer input
    if (num < 0) {
        printf("Error: Invalid integer input.\n");
        error_handler("Error converting string to integer");
    }

    file = fopen("output.txt", "w");

    // Error handling scenario 3: Checking for file I/O errors
    if (file == NULL) {
        perror("Error opening file");
        error_handler("Error in file I/O");
    }

    for (i = 0; i < num; i++) {
        fprintf(file, "%d ", i);
    }

    fclose(file);
    printf("Data written to output.txt successfully.\n");

    return EXIT_SUCCESS;
}