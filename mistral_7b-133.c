//MISTRAL-7B DATASET v1.0 Category: File handling ; Style: systematic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define FILE_NAME "example.txt"

void reverse_string(char* str) {
    int len = strlen(str);
    for (int i = 0; i < len / 2; i++) {
        char temp = str[i];
        str[i] = str[len - i - 1];
        str[len - i - 1] = temp;
    }
}

int main() {
    FILE *file;
    char buffer[100];
    char line[100];

    // Open the file in read-write mode
    file = fopen(FILE_NAME, "r+");
    if (file == NULL) {
        printf("Error opening file.\n");
        return 1;
    }

    // Read the contents of the file into a buffer
    fgets(buffer, sizeof(buffer), file);
    fgets(line, sizeof(line), file);

    // Close the file
    fclose(file);

    // Perform some operations on the read data
    printf("Original data:\nBuffer: %s\nLine: %s\n", buffer, line);

    // Reverse the contents of the line
    reverse_string(line);

    // Open the file in write-only mode
    file = fopen(FILE_NAME, "w");
    if (file == NULL) {
        printf("Error opening file for writing.\n");
        return 1;
    }

    // Write the reversed line back to the file
    fprintf(file, "%s", line);

    // Close the file
    fclose(file);

    // Print the results
    printf("\nReversed data:\nBuffer: %s\nLine: %s\n", buffer, line);

    return 0;
}