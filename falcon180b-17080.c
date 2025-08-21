//Falcon-180B DATASET v1.0 Category: Text processing ; Style: random
#include <stdio.h>
#include <stdlib.h>
#include <ctype.h>
#include <string.h>
#include <time.h>

#define MAX_WORDS 10000
#define MAX_WORD_LENGTH 50

typedef struct {
    char word[MAX_WORD_LENGTH+1];
    int count;
} WordCount;

void read_file(FILE *file, char *buffer, int max_size) {
    int ch;
    int i = 0;

    while ((ch = fgetc(file))!= EOF) {
        if (i >= max_size - 1) {
            fprintf(stderr, "Buffer overflow\n");
            exit(EXIT_FAILURE);
        }
        buffer[i++] = ch;
    }
    buffer[i] = '\0';
}

int is_word(char c) {
    return (isalnum(c) || c == '\'');
}

void process_word(char *word, int *word_length) {
    int i;

    for (i = 0; i < *word_length; i++) {
        if (!is_word(word[i])) {
            word[i] = '\0';
            *word_length = i;
            break;
        }
    }
}

void count_words(char *buffer, int size, WordCount words[], int num_words) {
    char *word = buffer;
    int word_length = 0;

    while (word_length < size) {
        if (is_word(word[word_length])) {
            word_length++;
        } else {
            process_word(word, &word_length);
            if (num_words >= MAX_WORDS) {
                fprintf(stderr, "Too many words\n");
                exit(EXIT_FAILURE);
            }
            strcpy(words[num_words].word, word);
            words[num_words].count = 1;
            num_words++;
        }
    }
}

void print_word_counts(WordCount words[], int num_words) {
    int i;

    for (i = 0; i < num_words; i++) {
        printf("%s: %d\n", words[i].word, words[i].count);
    }
}

int main(int argc, char *argv[]) {
    FILE *file;
    char buffer[1024];
    int size;
    WordCount words[MAX_WORDS];
    int num_words = 0;
    time_t start_time, end_time;

    if (argc!= 2) {
        fprintf(stderr, "Usage: %s <filename>\n", argv[0]);
        return 1;
    }

    file = fopen(argv[1], "r");
    if (file == NULL) {
        fprintf(stderr, "Error opening file\n");
        return 1;
    }

    time(&start_time);
    while ((size = fread(buffer, 1, sizeof(buffer), file)) > 0) {
        count_words(buffer, size, words, num_words);
    }
    time(&end_time);

    fclose(file);

    printf("Word counts:\n");
    print_word_counts(words, num_words);

    printf("\nExecution time: %.2f seconds\n", difftime(end_time, start_time));

    return 0;
}