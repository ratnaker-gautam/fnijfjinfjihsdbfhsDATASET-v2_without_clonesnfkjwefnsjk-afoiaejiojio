//Code Llama-13B DATASET v1.0 Category: File handling ; Style: surprised
// File handling program in a surprised style
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

int main() {
    // Open file for reading
    FILE *fp = fopen("file.txt", "r");
    if (fp == NULL) {
        printf("Error opening file\n");
        return 1;
    }

    // Read file contents
    char buffer[1024];
    while (fgets(buffer, 1024, fp) != NULL) {
        printf("%s", buffer);
    }

    // Close file
    fclose(fp);

    // Create a new file
    fp = fopen("newfile.txt", "w");
    if (fp == NULL) {
        printf("Error creating file\n");
        return 1;
    }

    // Write to file
    fprintf(fp, "This is a new file\n");

    // Close file
    fclose(fp);

    // Open file for appending
    fp = fopen("newfile.txt", "a");
    if (fp == NULL) {
        printf("Error opening file\n");
        return 1;
    }

    // Append to file
    fprintf(fp, "This is appended text\n");

    // Close file
    fclose(fp);

    return 0;
}