//Falcon-180B DATASET v1.0 Category: Spell checking ; Style: random
#include <stdio.h>
#include <stdlib.h>
#include <ctype.h>
#include <string.h>
#include <stdbool.h>

#define MAX_WORDS 10000
#define MAX_WORD_LENGTH 50

typedef struct word {
    char word[MAX_WORD_LENGTH];
    int frequency;
} Word;

Word words[MAX_WORDS];
int num_words = 0;

bool is_word(char *word) {
    int i;
    for (i = 0; i < strlen(word); i++) {
        if (!isalpha(word[i])) {
            return false;
        }
    }
    return true;
}

void add_word(char *word) {
    int i;
    for (i = 0; i < num_words; i++) {
        if (strcmp(words[i].word, word) == 0) {
            words[i].frequency++;
            return;
        }
    }
    if (num_words >= MAX_WORDS) {
        printf("Error: Maximum number of words reached.\n");
        exit(1);
    }
    strcpy(words[num_words].word, word);
    words[num_words].frequency = 1;
    num_words++;
}

void print_words(void) {
    int i;
    for (i = 0; i < num_words; i++) {
        printf("%s %d\n", words[i].word, words[i].frequency);
    }
}

void spell_check(char *filename) {
    FILE *file;
    char word[MAX_WORD_LENGTH];
    char line[1000];
    int i;

    file = fopen(filename, "r");
    if (file == NULL) {
        printf("Error: Could not open file %s.\n", filename);
        exit(1);
    }

    while (fgets(line, 1000, file)!= NULL) {
        int word_count = 0;
        char *token;

        token = strtok(line, ",.?!;:");
        while (token!= NULL) {
            if (is_word(token)) {
                add_word(token);
                word_count++;
            }
            token = strtok(NULL, ",.?!;:");
        }
        if (word_count == 0) {
            printf("Error: Line contains no words.\n");
        }
    }

    fclose(file);
}

int main(int argc, char *argv[]) {
    if (argc < 2) {
        printf("Usage: %s filename\n", argv[0]);
        exit(1);
    }
    spell_check(argv[1]);
    print_words();
    return 0;
}