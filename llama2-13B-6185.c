//LLAMA2-13B DATASET v1.0 Category: Text processing ; Style: active
#include <stdio.h>
#include <string.h>
#include <stdlib.h>

#define MAX_LINE_LENGTH 1024
#define MAX_DEPTH 5

// Function to process a line of text
void process_line(char *line) {
    // Check if the line is empty
    if (strlen(line) == 0) {
        return;
    }

    // Split the line into words
    char *words[10];
    int word_count = split_words(line, words, 10);

    // Print each word in a different color
    for (int i = 0; i < word_count; i++) {
        printf("%s%s", (i == 0) ? "" : " ", words[i]);
        if (i % 2 == 0) {
            printf("blue");
        } else {
            printf("red");
        }
        printf("\n");
    }
}

// Function to split a line into words
int split_words(char *line, char **words, int max_words) {
    int word_count = 0;
    char *word = strtok(line, " ");

    while (word != NULL && word_count < max_words) {
        words[word_count] = word;
        word_count++;
        word = strtok(NULL, " ");
    }

    return word_count;
}

int main() {
    char line[MAX_LINE_LENGTH];
    int depth = 0;

    while (fgets(line, MAX_LINE_LENGTH, stdin) != NULL) {
        process_line(line);
        depth++;

        if (depth >= MAX_DEPTH) {
            break;
        }
    }

    return 0;
}