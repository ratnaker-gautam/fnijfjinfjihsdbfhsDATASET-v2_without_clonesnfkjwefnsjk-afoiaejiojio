//GPT-4o-mini DATASET v1.0 Category: Text processing ; Style: peaceful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LINE_LENGTH 256
#define MAX_WORD_LENGTH 32
#define MAX_WORDS 50
#define FILE_NAME "peaceful_text.txt"

void print_instructions() {
    printf("Welcome to the Peaceful Text Processor!\n");
    printf("This program will read a text file, analyze its content,\n");
    printf("and present various insights in a gentle manner.\n\n");
}

void read_file_and_process(const char *filename) {
    FILE *file = fopen(filename, "r");
    if (file == NULL) {
        printf("Could not open file %s\n", filename);
        return;
    }

    char line[MAX_LINE_LENGTH];
    int line_count = 0;
    int word_count = 0;
    char *words[MAX_WORDS];
    int word_frequency[MAX_WORDS] = {0};

    // Initialize word storage
    for (int i = 0; i < MAX_WORDS; i++) {
        words[i] = (char *)malloc(MAX_WORD_LENGTH * sizeof(char));
    }

    while (fgets(line, sizeof(line), file)) {
        line_count++;
        char *token = strtok(line, " \n");
        while (token != NULL) {
            // Store unique words and their frequency
            int found = 0;
            for (int i = 0; i < word_count; i++) {
                if (strcmp(words[i], token) == 0) {
                    word_frequency[i]++;
                    found = 1;
                    break;
                }
            }
            if (!found && word_count < MAX_WORDS) {
                strcpy(words[word_count], token);
                word_frequency[word_count] = 1;
                word_count++;
            }
            token = strtok(NULL, " \n");
        }
    }

    fclose(file);
    printf("\n--- Analysis Complete ---\n");
    printf("Total lines read: %d\n", line_count);
    printf("Unique words found: %d\n\n", word_count);

    // Display word frequency in a peaceful manner
    printf("Word Frequency:\n");
    for (int i = 0; i < word_count; i++) {
        printf("%-15s : %d\n", words[i], word_frequency[i]);
    }

    // Free allocated memory
    for (int i = 0; i < MAX_WORDS; i++) {
        free(words[i]);
    }
}

int main() {
    print_instructions();
    read_file_and_process(FILE_NAME);
    printf("\nThank you for using the Peaceful Text Processor. Have a nice day!\n");
    return 0;
}