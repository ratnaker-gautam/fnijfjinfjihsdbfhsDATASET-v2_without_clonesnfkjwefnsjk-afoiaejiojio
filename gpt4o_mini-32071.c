//GPT-4o-mini DATASET v1.0 Category: Text processing ; Style: Alan Turing
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LINE_LENGTH 1024
#define MAX_LINES 100

// Function to read lines from a file
int read_lines(const char *filename, char lines[MAX_LINES][MAX_LINE_LENGTH]) {
    FILE *file = fopen(filename, "r");
    if (!file) {
        fprintf(stderr, "Could not open file %s\n", filename);
        return -1;
    }

    int count = 0;
    while (count < MAX_LINES && fgets(lines[count], MAX_LINE_LENGTH, file)) {
        // Remove newline character if present
        lines[count][strcspn(lines[count], "\n")] = 0;
        count++;
    }

    fclose(file);
    return count;
}

// Function to process lines to count occurrences of each word
void process_lines(char lines[MAX_LINES][MAX_LINE_LENGTH], int line_count, 
                   int word_count[MAX_LINE_LENGTH], char words[MAX_LINE_LENGTH][MAX_LINE_LENGTH]) {
    for (int i = 0; i < line_count; i++) {
        char *line = lines[i];
        char *token = strtok(line, " ");
        
        while (token) {
            int word_found = 0;
            for (int j = 0; j < line_count; j++) {
                if (strcmp(words[j], token) == 0) {
                    word_count[j]++;
                    word_found = 1;
                    break;
                }
            }
            if (!word_found) {
                strcpy(words[line_count], token);
                word_count[line_count]++;
                line_count++;
            }
            token = strtok(NULL, " ");
        }
    }
}

// Function to sort word count
void sort_words(int word_count[MAX_LINE_LENGTH], char words[MAX_LINE_LENGTH][MAX_LINE_LENGTH], int total_words) {
    for (int i = 0; i < total_words - 1; i++) {
        for (int j = 0; j < total_words - i - 1; j++) {
            if (word_count[j] < word_count[j + 1]) {
                // Swap counts
                int temp_count = word_count[j];
                word_count[j] = word_count[j + 1];
                word_count[j + 1] = temp_count;

                // Swap words
                char temp_word[MAX_LINE_LENGTH];
                strcpy(temp_word, words[j]);
                strcpy(words[j], words[j + 1]);
                strcpy(words[j + 1], temp_word);
            }
        }
    }
}

// Function to display the word occurrences
void display_word_counts(int word_count[MAX_LINE_LENGTH], char words[MAX_LINE_LENGTH][MAX_LINE_LENGTH], int total_words) {
    printf("Word occurrences:\n");
    for (int i = 0; i < total_words; i++) {
        printf("%s: %d\n", words[i], word_count[i]);
    }
}

int main(int argc, char *argv[]) {
    if (argc != 2) {
        fprintf(stderr, "Usage: %s <filename>\n", argv[0]);
        return 1;
    }

    char lines[MAX_LINES][MAX_LINE_LENGTH];
    char words[MAX_LINE_LENGTH][MAX_LINE_LENGTH] = {0};
    int word_count[MAX_LINE_LENGTH] = {0};

    int line_count = read_lines(argv[1], lines);
    if (line_count < 0) {
        return 1; // Error reading lines
    }

    process_lines(lines, line_count, word_count, words);
    sort_words(word_count, words, line_count);
    display_word_counts(word_count, words, line_count);

    return 0;
}