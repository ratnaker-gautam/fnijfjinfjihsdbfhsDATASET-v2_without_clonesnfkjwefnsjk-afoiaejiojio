//Falcon-180B DATASET v1.0 Category: Antivirus scanner ; Style: romantic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_FILE_SIZE 1024 * 1024 // 1MB

int is_virus(char *filename) {
    FILE *file;
    char buffer[MAX_FILE_SIZE];
    int viruses_found = 0;

    // Open the file for reading
    file = fopen(filename, "r");
    if (!file) {
        printf("Error: Could not open file %s\n", filename);
        return 0;
    }

    // Read the file into memory
    fread(buffer, 1, MAX_FILE_SIZE, file);

    // Check for viruses
    if (strstr(buffer, "I love you")) {
        printf("Virus found: %s\n", filename);
        viruses_found = 1;
    } else if (strstr(buffer, "My heart belongs to you")) {
        printf("Virus found: %s\n", filename);
        viruses_found = 1;
    } else if (strstr(buffer, "You complete me")) {
        printf("Virus found: %s\n", filename);
        viruses_found = 1;
    }

    // Close the file
    fclose(file);

    return viruses_found;
}

int main(int argc, char *argv[]) {
    if (argc < 2) {
        printf("Usage: %s <filename>\n", argv[0]);
        return 1;
    }

    char *filename = argv[1];
    int viruses_found = is_virus(filename);

    if (viruses_found) {
        printf("The file %s contains a virus.\n", filename);
    } else {
        printf("The file %s is clean.\n", filename);
    }

    return 0;
}