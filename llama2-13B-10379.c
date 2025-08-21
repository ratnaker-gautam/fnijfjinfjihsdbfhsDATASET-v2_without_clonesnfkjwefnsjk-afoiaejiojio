//LLAMA2-13B DATASET v1.0 Category: Text processing ; Style: careful
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <time.h>

#define MAX_LINE_LENGTH 1024
#define MAX_WORD_COUNT 100

// Function to count the number of words in a line
int count_words(const char *line) {
    int word_count = 0;
    char *token = strtok(line, " ");
    while (token != NULL) {
        word_count++;
        token = strtok(NULL, " ");
    }
    return word_count;
}

// Function to print the first word of each line in uppercase
void print_first_word(const char *line) {
    char *token = strtok(line, " ");
    if (token != NULL) {
        printf("%s ", token);
    }
}

// Function to replace all occurrences of a word in a line
void replace_word(char *line, const char *old_word, const char *new_word) {
    char *token = strtok(line, " ");
    while (token != NULL) {
        if (strcmp(token, old_word) == 0) {
            token = strtok(NULL, " ");
            strcpy(token, new_word);
        }
        print_first_word(line);
        token = strtok(NULL, " ");
    }
}

int main() {
    // Read a text file line by line
    FILE *file = fopen("text.txt", "r");
    if (file == NULL) {
        perror("Error opening file");
        return 1;
    }
    char line[MAX_LINE_LENGTH];
    while (fgets(line, MAX_LINE_LENGTH, file) != NULL) {
        // Count the number of words in the line
        int word_count = count_words(line);
        printf("%d words in %s\n", word_count, line);
        // Replace all occurrences of the word "sad" with "happy"
        replace_word(line, "sad", "happy");
        print_first_word(line);
    }
    fclose(file);
    return 0;
}