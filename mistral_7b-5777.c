//MISTRAL-7B DATASET v1.0 Category: Performance-Critical Component ; Style: safe
#include <stdint.h>
#include <stdbool.h>
#include <string.h>
#include <stdlib.h>
#include <stdio.h>

#define MAX_BUFFER_SIZE 1024
#define MAX_WORD_SIZE 32

typedef struct {
    uint8_t buffer[MAX_BUFFER_SIZE];
    uint16_t position;
} CircularBuffer;

CircularBuffer cb;
char words[MAX_WORD_SIZE][MAX_WORD_SIZE];
int num_words;

void init() {
    cb.position = 0;
    memset(cb.buffer, 0, MAX_BUFFER_SIZE);
}

void parse_line(char *line) {
    CircularBuffer *cb_ptr = &cb;
    char *token;
    char word[MAX_WORD_SIZE];

    init();

    token = strtok(line, " ");
    while (token != NULL) {
        strncpy(word, token, MAX_WORD_SIZE - 1);
        word[MAX_WORD_SIZE - 1] = '\0';

        if (cb_ptr->position + strlen(word) + 1 > MAX_BUFFER_SIZE) {
            // Buffer overflow, discard this word
            continue;
        }

        strcat(cb_ptr->buffer + cb_ptr->position, word);
        strcat(cb_ptr->buffer + cb_ptr->position, " ");
        cb_ptr->position += strlen(word) + 1;

        strcpy(words[num_words], word);
        num_words++;

        token = strtok(NULL, " ");
    }
}

void print_words() {
    int i;

    for (i = 0; i < num_words; i++) {
        printf("%s ", words[i]);
    }

    printf("\n");
}

int main() {
    char line[MAX_BUFFER_SIZE];

    while (1) {
        fgets(line, MAX_BUFFER_SIZE, stdin);
        parse_line(line);
        print_words();
        num_words = 0;
    }

    return 0;
}