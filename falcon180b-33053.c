//Falcon-180B DATASET v1.0 Category: Greedy Algorithms ; Style: authentic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <stdbool.h>

#define MAX_LINE_LENGTH 1000
#define MAX_VOCABULARY_SIZE 1000

typedef struct {
    char *word;
    int frequency;
} Vocabulary;

Vocabulary vocabulary[MAX_VOCABULARY_SIZE];
int vocabulary_size = 0;

char *line = NULL;
size_t line_capacity = 0;

void read_file(FILE *file) {
    while (getline(&line, &line_capacity, file)!= -1) {
        char *word = strtok(line, " \t\n\r\f\v.?!;:,");
        while (word!= NULL) {
            int index = find_vocabulary_index(word);
            if (index == -1) {
                add_vocabulary(word);
            }
            increment_frequency(index);
            word = strtok(NULL, " \t\n\r\f\v.?!;:,");
        }
        free(line);
        line = NULL;
        line_capacity = 0;
    }
}

int find_vocabulary_index(char *word) {
    for (int i = 0; i < vocabulary_size; i++) {
        if (strcmp(word, vocabulary[i].word) == 0) {
            return i;
        }
    }
    return -1;
}

void add_vocabulary(char *word) {
    if (vocabulary_size == MAX_VOCABULARY_SIZE) {
        printf("Vocabulary is full.\n");
        return;
    }
    vocabulary[vocabulary_size].word = strdup(word);
    vocabulary[vocabulary_size].frequency = 1;
    vocabulary_size++;
}

void increment_frequency(int index) {
    if (index >= 0 && index < vocabulary_size) {
        vocabulary[index].frequency++;
    }
}

void print_vocabulary() {
    for (int i = 0; i < vocabulary_size; i++) {
        printf("%s: %d\n", vocabulary[i].word, vocabulary[i].frequency);
    }
}

int main() {
    FILE *file = fopen("input.txt", "r");
    if (file == NULL) {
        printf("Error: Could not open file.\n");
        return 1;
    }
    read_file(file);
    fclose(file);
    print_vocabulary();
    return 0;
}