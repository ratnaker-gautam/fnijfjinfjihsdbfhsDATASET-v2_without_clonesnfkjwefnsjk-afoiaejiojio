//Falcon-180B DATASET v1.0 Category: Text processing ; Style: complete
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_WORDS 100
#define MAX_WORD_LENGTH 50

typedef struct {
    char word[MAX_WORD_LENGTH];
    int count;
} WordCount;

void read_file(FILE* file, char* buffer, int max_size) {
    int ch;
    int index = 0;

    while ((ch = fgetc(file))!= EOF) {
        if (index >= max_size - 1) {
            fprintf(stderr, "Buffer overflow\n");
            exit(1);
        }
        buffer[index++] = ch;
    }
    buffer[index] = '\0';
}

void process_line(char* line, WordCount words[MAX_WORDS]) {
    char* token;
    int i = 0;

    token = strtok(line, ",.?!;:");

    while (token!= NULL) {
        if (i >= MAX_WORDS) {
            fprintf(stderr, "Too many words\n");
            exit(1);
        }
        strcpy(words[i].word, token);
        words[i].count = 1;
        i++;
        token = strtok(NULL, ",.?!;:");
    }
}

void print_word_counts(WordCount words[MAX_WORDS], int num_words) {
    int i;

    for (i = 0; i < num_words; i++) {
        printf("%s: %d\n", words[i].word, words[i].count);
    }
}

int main() {
    FILE* file;
    char buffer[1024];
    WordCount words[MAX_WORDS];
    int num_words = 0;

    file = fopen("input.txt", "r");

    if (file == NULL) {
        fprintf(stderr, "Error opening file\n");
        exit(1);
    }

    while (fgets(buffer, sizeof(buffer), file)!= NULL) {
        process_line(buffer, words);
        num_words++;
    }

    fclose(file);

    print_word_counts(words, num_words);

    return 0;
}