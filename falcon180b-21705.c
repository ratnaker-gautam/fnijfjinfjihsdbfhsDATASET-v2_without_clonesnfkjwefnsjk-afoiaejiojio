//Falcon-180B DATASET v1.0 Category: Text Summarizer ; Style: inquisitive
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_SENTENCE_LENGTH 1000
#define MAX_WORD_LENGTH 100
#define STOP_WORDS_COUNT 7

char stop_words[STOP_WORDS_COUNT][MAX_WORD_LENGTH] = {"a", "an", "the", "and", "or", "but", "for"};

int is_stop_word(char* word) {
    int i;
    for (i = 0; i < STOP_WORDS_COUNT; i++) {
        if (strcmp(word, stop_words[i]) == 0) {
            return 1;
        }
    }
    return 0;
}

int get_word_count(char* sentence) {
    int count = 0;
    char* word = strtok(sentence, " ");
    while (word!= NULL) {
        count++;
        word = strtok(NULL, " ");
    }
    return count;
}

void remove_stop_words(char* sentence) {
    char* word = strtok(sentence, " ");
    while (word!= NULL) {
        if (!is_stop_word(word)) {
            printf("%s ", word);
        }
        word = strtok(NULL, " ");
    }
    printf("\n");
}

int main() {
    FILE* input_file;
    char input_buffer[MAX_SENTENCE_LENGTH];
    input_file = fopen("input.txt", "r");

    if (input_file == NULL) {
        printf("Error: Unable to open input file.\n");
        exit(1);
    }

    while (fgets(input_buffer, MAX_SENTENCE_LENGTH, input_file)!= NULL) {
        int word_count = get_word_count(input_buffer);
        printf("Original sentence: %s\n", input_buffer);
        printf("Word count: %d\n", word_count);
        remove_stop_words(input_buffer);
    }

    fclose(input_file);
    return 0;
}