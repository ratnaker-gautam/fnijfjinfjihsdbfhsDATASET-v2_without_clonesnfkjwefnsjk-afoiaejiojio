//LLAMA2-13B DATASET v1.0 Category: File handling ; Style: random
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_FILES 10
#define MAX_NAME_LEN 20

// Global variables
FILE *files[MAX_FILES];
char current_file[MAX_NAME_LEN];
int current_file_num = 0;

// Function to open a file
void open_file(char *filename) {
    int i;
    for (i = 0; i < MAX_FILES; i++) {
        if (files[i] == NULL) {
            break;
        }
    }
    if (i == MAX_FILES) {
        printf("Error: Too many files open!\n");
        return;
    }
    files[i] = fopen(filename, "r");
    if (files[i] == NULL) {
        printf("Error: Failed to open file %s\n", filename);
    }
    current_file_num = i;
}

// Function to read from the current file
void read_file() {
    int ch;
    while ((ch = fgetc(files[current_file_num])) != EOF) {
        printf("%c", ch);
    }
}

// Function to close the current file
void close_file() {
    if (files[current_file_num] != NULL) {
        fclose(files[current_file_num]);
        files[current_file_num] = NULL;
    }
}

// Function to randomly select a file to open
void select_file() {
    int i, j;
    for (i = 0; i < MAX_FILES; i++) {
        if (files[i] == NULL) {
            continue;
        }
        // Randomly select a file to open
        j = (int)(rand() % i);
        open_file(files[j]);
    }
}

int main() {
    srand(time(NULL));

    // Initialize the file arrays
    for (int i = 0; i < MAX_FILES; i++) {
        files[i] = NULL;
    }

    // Loop indefinitely
    while (1) {
        // Select a file to open randomly
        select_file();

        // Read from the current file
        read_file();

        // Close the current file
        close_file();

        // Wait for a key press
        system("pause");
    }

    return 0;
}