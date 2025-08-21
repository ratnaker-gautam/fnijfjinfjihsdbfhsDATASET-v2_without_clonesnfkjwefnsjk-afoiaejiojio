//Falcon2-11B DATASET v1.0 Category: File handling ; Style: romantic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Function to read the content of a file
void readFile(FILE *file, char *buffer, int size) {
    fseek(file, 0, SEEK_SET);
    fread(buffer, 1, size, file);
}

// Function to write the content to a file
void writeFile(FILE *file, char *buffer, int size) {
    fseek(file, 0, SEEK_END);
    fwrite(buffer, 1, size, file);
}

int main() {
    // Open the file for reading
    FILE *file = fopen("love_letter.txt", "r");
    if (file == NULL) {
        printf("Error opening file\n");
        return 1;
    }

    // Read the content of the file
    char buffer[1000];
    int size = sizeof(buffer);
    readFile(file, buffer, size);

    // Print the content of the file
    printf("Your love letter:\n%s\n", buffer);

    // Close the file
    fclose(file);

    // Open the file for writing
    file = fopen("love_letter_copy.txt", "w");
    if (file == NULL) {
        printf("Error opening file\n");
        return 1;
    }

    // Write the content to the file
    writeFile(file, buffer, size);

    // Close the file
    fclose(file);

    printf("Your love letter has been saved!\n");

    return 0;
}