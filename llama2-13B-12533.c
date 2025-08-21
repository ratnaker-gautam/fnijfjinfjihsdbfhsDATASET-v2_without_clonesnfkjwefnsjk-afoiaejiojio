//LLAMA2-13B DATASET v1.0 Category: Text processing ; Style: realistic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <assert.h>

#define MAX_WORD_LEN 20
#define MAX_LINE_LEN 1024

// Function to reverse a word
void reverse_word(char *word) {
    int i, j;
    char temp;

    for (i = 0, j = strlen(word) - 1; i < j; i++, j--) {
        temp = word[i];
        word[i] = word[j];
        word[j] = temp;
    }
}

// Function to remove duplicates from a line
void remove_dups(char *line) {
    char *token = strtok(line, " ");
    char *dup = NULL;

    while (token != NULL) {
        if (dup == NULL || strcmp(dup, token) != 0) {
            dup = token;
            printf("%s ", dup);
        }
        token = strtok(NULL, " ");
    }
    printf("\n");
}

// Function to count the number of occurrences of each word
void count_words(char *line) {
    char *token = strtok(line, " ");
    char *word = NULL;
    int count = 0;

    while (token != NULL) {
        if (word == NULL || strcmp(word, token) != 0) {
            word = token;
            count = 1;
        } else {
            count++;
        }
        token = strtok(NULL, " ");
    }
    printf("%s: %d\n", word, count);
}

int main(int argc, char *argv[]) {
    if (argc != 2) {
        printf("Usage: %s <input_file>\n", argv[0]);
        return 1;
    }

    char *input_file = argv[1];
    char line[MAX_LINE_LEN];
    char word[MAX_WORD_LEN];

    // Open input file
    FILE *file = fopen(input_file, "r");
    if (file == NULL) {
        perror("Failed to open input file");
        return 2;
    }

    // Read lines from input file
    while (fgets(line, MAX_LINE_LEN, file) != NULL) {
        // Remove duplicates from line
        remove_dups(line);

        // Count the number of occurrences of each word
        count_words(line);
    }

    // Close input file
    fclose(file);

    return 0;
}