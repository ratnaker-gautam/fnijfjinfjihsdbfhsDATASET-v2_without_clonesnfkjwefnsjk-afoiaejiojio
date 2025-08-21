//GPT-4o-mini DATASET v1.0 Category: Word Count Tool ; Style: protected
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_FILENAME 256
#define MAX_BUFFER 1024

// Function to count words in a string
int count_words(const char *buffer) {
    int state = 0; // 0 - outside a word, 1 - inside a word
    int word_count = 0;

    for (int i = 0; buffer[i] != '\0'; i++) {
        if (isspace(buffer[i])) {
            state = 0; // we are outside a word
        } else {
            if (state == 0) {
                state = 1; // we are inside a word, increment count
                word_count++;
            }
        }
    }
    return word_count;
}

// Function to read a file and count words
void process_file(const char *filename) {
    FILE *file = fopen(filename, "r");
    if (file == NULL) {
        perror("Error opening file");
        return;
    }

    char buffer[MAX_BUFFER];
    int total_word_count = 0;

    // Read the file line by line
    while (fgets(buffer, MAX_BUFFER, file) != NULL) {
        total_word_count += count_words(buffer);
    }

    fclose(file);
    printf("Total words in file '%s': %d\n", filename, total_word_count);
}

// Function to get file name from the user
void get_filename(char *filename) {
    printf("Enter the filename: ");
    fgets(filename, MAX_FILENAME, stdin);
    filename[strcspn(filename, "\n")] = 0;  // Remove newline character
}

// Main function
int main() {
    char filename[MAX_FILENAME];

    // Get the filename from user
    get_filename(filename);

    // Process the specified file
    process_file(filename);

    return 0;
}