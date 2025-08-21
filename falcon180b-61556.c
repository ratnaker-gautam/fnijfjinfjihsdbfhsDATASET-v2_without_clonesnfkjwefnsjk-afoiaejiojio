//Falcon-180B DATASET v1.0 Category: Text processing ; Style: Donald Knuth
#include <stdio.h>
#include <ctype.h>
#include <string.h>
#include <stdlib.h>

#define MAX_WORDS 1000
#define MAX_WORD_LENGTH 50

char *words[MAX_WORDS];
int num_words = 0;

void add_word(char *word) {
    if (num_words >= MAX_WORDS) {
        printf("Error: too many words\n");
        exit(1);
    }
    words[num_words++] = strdup(word);
}

int compare_words(const void *a, const void *b) {
    return strcmp(*(char **)a, *(char **)b);
}

void sort_words() {
    qsort(words, num_words, sizeof(char *), compare_words);
}

void print_words() {
    for (int i = 0; i < num_words; i++) {
        printf("%s\n", words[i]);
    }
}

int main() {
    char input_buffer[1024];
    char *token;
    int in_word = 0;
    while (fgets(input_buffer, sizeof(input_buffer), stdin)!= NULL) {
        token = strtok(input_buffer, " \t\r\n");
        while (token!= NULL) {
            if (in_word) {
                if (strlen(token) > MAX_WORD_LENGTH) {
                    printf("Error: word too long\n");
                    exit(1);
                }
                add_word(token);
            } else if (isalpha(token[0])) {
                in_word = 1;
            }
            token = strtok(NULL, " \t\r\n");
        }
    }
    sort_words();
    print_words();
    return 0;
}