//Falcon-180B DATASET v1.0 Category: File handling ; Style: protected
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LINE_LENGTH 1000
#define MAX_FILE_LENGTH 1000000

typedef struct {
    char filename[MAX_LINE_LENGTH];
    FILE *file;
    char buffer[MAX_FILE_LENGTH];
    int buffer_size;
} File;

int main() {
    File file;

    // Initialize the file structure
    file.filename[0] = '\0';
    file.file = NULL;
    file.buffer[0] = '\0';
    file.buffer_size = 0;

    // Prompt the user for the filename
    printf("Enter filename: ");
    scanf("%s", file.filename);

    // Open the file
    file.file = fopen(file.filename, "r");
    if (file.file == NULL) {
        printf("Error opening file.\n");
        exit(1);
    }

    // Read the file into the buffer
    fseek(file.file, 0, SEEK_END);
    file.buffer_size = ftell(file.file);
    rewind(file.file);
    fread(file.buffer, file.buffer_size, 1, file.file);

    // Close the file
    fclose(file.file);

    // Prompt the user for the search string
    printf("Enter search string: ");
    scanf("%s", file.buffer);

    // Search for the string
    int index = 0;
    while ((index = strstr(file.buffer, file.buffer))!= NULL) {
        printf("Found at position %d\n", index);
        index++;
    }

    // Prompt the user for the replacement string
    printf("Enter replacement string: ");
    scanf("%s", file.buffer);

    // Replace the string
    int count = 0;
    char *ptr = strstr(file.buffer, file.buffer);
    while (ptr!= NULL) {
        memmove(ptr + strlen(file.buffer), ptr + strlen(file.buffer) + strlen(file.buffer), strlen(file.buffer) - strlen(file.buffer) + strlen(file.buffer) + 1);
        count++;
        ptr = strstr(ptr, file.buffer);
    }

    // Open the file for writing
    file.file = fopen(file.filename, "w");
    if (file.file == NULL) {
        printf("Error opening file for writing.\n");
        exit(1);
    }

    // Write the modified buffer to the file
    fwrite(file.buffer, strlen(file.buffer), 1, file.file);

    // Close the file
    fclose(file.file);

    // Print the number of replacements made
    printf("Replacements made: %d\n", count);

    return 0;
}