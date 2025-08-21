//Falcon-180B DATASET v1.0 Category: Spell checking ; Style: sophisticated
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_WORDS 10000
#define MAX_WORD_LENGTH 20

struct word {
    char word[MAX_WORD_LENGTH];
    int count;
};

void read_words(struct word words[], int *num_words) {
    FILE *file;
    char line[MAX_WORD_LENGTH];
    char *word;

    file = fopen("words.txt", "r");
    if (file == NULL) {
        printf("Error opening words file.\n");
        exit(1);
    }

    *num_words = 0;

    while (fgets(line, MAX_WORD_LENGTH, file)!= NULL) {
        word = strtok(line, ",.?!;:");
        while (word!= NULL) {
            if (*num_words >= MAX_WORDS) {
                printf("Too many words in file.\n");
                exit(1);
            }

            strcpy(words[*num_words].word, word);
            words[*num_words].count = 0;

            (*num_words)++;

            word = strtok(NULL, ",.?!;:");
        }
    }

    fclose(file);
}

void spell_check(struct word words[], int num_words, char *text) {
    int i, j, k;
    char word[MAX_WORD_LENGTH];
    char *p;

    for (i = 0; i < strlen(text); i++) {
        if (isalpha(text[i])) {
            p = &text[i];
            while (isalpha(p[0])) {
                p++;
            }

            strncpy(word, &text[i], p - &text[i]);
            word[p - &text[i]] = '\0';

            for (j = 0; j < num_words; j++) {
                if (strcmp(word, words[j].word) == 0) {
                    words[j].count++;
                    break;
                }
            }
        }
    }
}

void print_misspelled_words(struct word words[], int num_words) {
    int i;

    for (i = 0; i < num_words; i++) {
        if (words[i].count == 0) {
            printf("%s\n", words[i].word);
        }
    }
}

int main() {
    struct word words[MAX_WORDS];
    int num_words;

    read_words(words, &num_words);

    char text[100000];
    printf("Enter text to spell check: ");
    fgets(text, sizeof(text), stdin);

    spell_check(words, num_words, text);

    print_misspelled_words(words, num_words);

    return 0;
}