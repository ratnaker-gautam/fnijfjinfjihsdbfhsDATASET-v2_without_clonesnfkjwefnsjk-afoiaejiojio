//Falcon-180B DATASET v1.0 Category: Antivirus scanner ; Style: Dennis Ritchie
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_FILE_SIZE 1000000 // Maximum file size in bytes

// Function prototypes
int is_virus(char *filename);
void scan_file(char *filename);

int main(int argc, char *argv[]) {
    if (argc < 2) {
        printf("Usage: %s <filename>\n", argv[0]);
        return 1;
    }

    char *filename = argv[1];
    int result = is_virus(filename);

    if (result == 0) {
        printf("File is clean.\n");
    } else {
        printf("Virus detected!\n");
    }

    return 0;
}

int is_virus(char *filename) {
    FILE *file;
    char buffer[MAX_FILE_SIZE];
    int size = 0;
    int virus_found = 0;

    file = fopen(filename, "rb");
    if (file == NULL) {
        printf("Error opening file.\n");
        return -1;
    }

    while (fread(buffer + size, 1, MAX_FILE_SIZE - size, file) > 0) {
        size += fread(buffer + size, 1, MAX_FILE_SIZE - size, file);
    }

    fclose(file);

    for (int i = 0; i < size; i++) {
        if (buffer[i] == 0x4D5A && buffer[i + 1] == 0x0000) { // Check for MZ header
            virus_found = 1;
            break;
        }
    }

    if (virus_found) {
        printf("Virus detected in %s.\n", filename);
    }

    return virus_found;
}

void scan_file(char *filename) {
    FILE *file;
    char buffer[MAX_FILE_SIZE];
    int size = 0;

    file = fopen(filename, "rb");
    if (file == NULL) {
        printf("Error opening file.\n");
        return;
    }

    while (fread(buffer + size, 1, MAX_FILE_SIZE - size, file) > 0) {
        size += fread(buffer + size, 1, MAX_FILE_SIZE - size, file);
    }

    fclose(file);

    for (int i = 0; i < size; i++) {
        if (buffer[i] == 0x4D5A && buffer[i + 1] == 0x0000) { // Check for MZ header
            printf("Virus detected in %s.\n", filename);
        }
    }
}