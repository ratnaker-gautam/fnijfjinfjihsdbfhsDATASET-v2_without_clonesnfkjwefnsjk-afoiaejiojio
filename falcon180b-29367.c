//Falcon-180B DATASET v1.0 Category: Spell checking ; Style: authentic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_WORDS 1000
#define MAX_WORD_LENGTH 20

typedef struct {
    char word[MAX_WORD_LENGTH];
    int count;
} word_t;

word_t words[MAX_WORDS];
int num_words = 0;

void add_word(char *word) {
    if (num_words >= MAX_WORDS) {
        printf("Error: Maximum number of words reached.\n");
        return;
    }
    strcpy(words[num_words].word, word);
    words[num_words].count = 1;
    num_words++;
}

void spell_check(char *filename) {
    FILE *file;
    char line[100];
    char word[MAX_WORD_LENGTH];
    char *token;
    int i;

    file = fopen(filename, "r");
    if (file == NULL) {
        printf("Error: Could not open file %s.\n", filename);
        return;
    }

    while (fgets(line, sizeof(line), file)!= NULL) {
        token = strtok(line, ",.!?;:");
        while (token!= NULL) {
            strcpy(word, token);
            for (i = 0; i < strlen(word); i++) {
                if (!isalpha(word[i])) {
                    word[i] = '\0';
                }
            }
            if (strlen(word) > 0) {
                i = 0;
                while (i < num_words) {
                    if (strcmp(word, words[i].word) == 0) {
                        words[i].count++;
                        break;
                    }
                    i++;
                }
                if (i == num_words) {
                    add_word(word);
                }
            }
            token = strtok(NULL, ",.!?;:");
        }
    }

    fclose(file);

    printf("Spell check complete.\n");

    for (i = 0; i < num_words; i++) {
        printf("%s: %d\n", words[i].word, words[i].count);
    }
}

int main(int argc, char *argv[]) {
    if (argc < 2) {
        printf("Usage: %s filename\n", argv[0]);
        return 1;
    }

    spell_check(argv[1]);

    return 0;
}