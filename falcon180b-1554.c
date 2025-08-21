//Falcon-180B DATASET v1.0 Category: Alien Language Translator ; Style: configurable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_WORDS 1000
#define MAX_WORD_LEN 20

typedef struct {
    char word[MAX_WORD_LEN];
    int count;
} WordCount;

char input[MAX_WORD_LEN];
char output[MAX_WORD_LEN];
int current_word_length = 0;
int current_output_length = 0;
int total_words = 0;
WordCount word_counts[MAX_WORDS];

void add_word(char* word) {
    int i;
    for (i = 0; i < total_words; i++) {
        if (strcmp(word, word_counts[i].word) == 0) {
            word_counts[i].count++;
            return;
        }
    }
    if (total_words >= MAX_WORDS) {
        printf("Error: too many words\n");
        exit(1);
    }
    strcpy(word_counts[total_words].word, word);
    word_counts[total_words].count = 1;
    total_words++;
}

void generate_output() {
    int i;
    for (i = 0; i < total_words; i++) {
        int j;
        for (j = 0; j < word_counts[i].count; j++) {
            strcat(output, word_counts[i].word);
            if (j!= word_counts[i].count - 1) {
                strcat(output, " ");
            }
        }
        if (i!= total_words - 1) {
            strcat(output, " ");
        }
    }
}

int main() {
    char line[MAX_WORD_LEN];
    while (fgets(line, MAX_WORD_LEN, stdin)!= NULL) {
        int i;
        for (i = 0; i < strlen(line); i++) {
            if (isalpha(line[i])) {
                strcat(input, tolower(line[i]));
            } else {
                if (current_word_length > 0) {
                    add_word(input);
                    current_word_length = 0;
                }
            }
        }
    }
    if (current_word_length > 0) {
        add_word(input);
    }
    generate_output();
    printf("%s\n", output);
    return 0;
}