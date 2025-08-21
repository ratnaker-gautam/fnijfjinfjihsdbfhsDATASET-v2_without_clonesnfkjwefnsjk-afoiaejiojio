//Falcon-180B DATASET v1.0 Category: Text processing ; Style: asynchronous
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_BUFFER_SIZE 1024
#define MAX_WORD_LENGTH 100

typedef struct {
    char *word;
    int count;
} WordCount;

int main() {
    FILE *input_file = fopen("input.txt", "r");
    if (input_file == NULL) {
        printf("Error: Could not open input file.\n");
        exit(1);
    }

    char buffer[MAX_BUFFER_SIZE];
    char *line = NULL;
    size_t line_size = 0;
    WordCount word_counts[MAX_WORD_LENGTH];
    int num_words = 0;

    while ((line_size = getline(&line, &line_size, input_file)) > 0) {
        int word_index = 0;
        char *token = strtok(line, " \t\n\r\f\v");
        while (token!= NULL && word_index < MAX_WORD_LENGTH) {
            int word_length = strlen(token);
            if (word_length > MAX_WORD_LENGTH - 1) {
                word_length = MAX_WORD_LENGTH - 1;
            }
            strncpy(word_counts[word_index].word, token, word_length);
            word_counts[word_index].word[word_length] = '\0';
            word_counts[word_index].count = 1;
            word_index++;
            token = strtok(NULL, " \t\n\r\f\v");
        }
        num_words = word_index;
    }

    for (int i = 0; i < num_words; i++) {
        printf("%s: %d\n", word_counts[i].word, word_counts[i].count);
    }

    fclose(input_file);
    return 0;
}