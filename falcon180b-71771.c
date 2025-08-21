//Falcon-180B DATASET v1.0 Category: Alien Language Translator ; Style: intelligent
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_WORDS 1000
#define MAX_WORD_LENGTH 20

typedef struct {
    char word[MAX_WORD_LENGTH];
    int count;
} word_count_t;

word_count_t words[MAX_WORDS];
int num_words = 0;

void add_word(char* word) {
    int i;
    for (i = 0; i < num_words; i++) {
        if (strcmp(word, words[i].word) == 0) {
            words[i].count++;
            return;
        }
    }
    if (num_words >= MAX_WORDS) {
        printf("Error: Maximum number of words reached.\n");
        exit(1);
    }
    strcpy(words[num_words].word, word);
    words[num_words].count = 1;
    num_words++;
}

void print_word_counts() {
    int i;
    for (i = 0; i < num_words; i++) {
        printf("%s: %d\n", words[i].word, words[i].count);
    }
}

int main() {
    char line[1000];
    char word[MAX_WORD_LENGTH];
    int i, j;

    printf("Enter text to analyze:\n");
    fgets(line, sizeof(line), stdin);

    char* token = strtok(line, ",.?!;:");
    while (token!= NULL) {
        int len = strlen(token);
        if (len > MAX_WORD_LENGTH) {
            printf("Error: Word too long.\n");
            exit(1);
        }
        strcpy(word, token);
        for (i = 0; i < strlen(word); i++) {
            if (!isalpha(word[i])) {
                word[i] = '\0';
                len = i;
                break;
            }
        }
        add_word(word);
        token = strtok(NULL, ",.?!;:");
    }

    printf("Word count:\n");
    print_word_counts();

    return 0;
}