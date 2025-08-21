//Falcon-180B DATASET v1.0 Category: Spell checking ; Style: relaxed
#include <stdio.h>
#include <stdlib.h>
#include <ctype.h>
#include <string.h>

#define MAX_WORDS 10000
#define MAX_WORD_LENGTH 20

typedef struct {
    char word[MAX_WORD_LENGTH];
    int count;
} Word;

void loadWords(Word *words, int *numWords, FILE *file) {
    char line[MAX_WORD_LENGTH];
    int i = 0;

    while (fgets(line, MAX_WORD_LENGTH, file)) {
        if (i >= MAX_WORDS) {
            printf("Error: Too many words!\n");
            exit(1);
        }

        int len = strlen(line);
        if (len > MAX_WORD_LENGTH) {
            printf("Error: Word too long!\n");
            exit(1);
        }

        strcpy(words[i].word, line);
        words[i].count = 0;
        i++;
    }

    *numWords = i;
}

void spellCheck(Word *words, int numWords, char *text) {
    int i = 0;
    while (i < strlen(text)) {
        char word[MAX_WORD_LENGTH];
        int len = 0;

        while (isalpha(text[i])) {
            word[len++] = tolower(text[i]);
            i++;
        }
        word[len] = '\0';

        int j;
        for (j = 0; j < numWords; j++) {
            if (strcmp(word, words[j].word) == 0) {
                words[j].count++;
                break;
            }
        }

        if (j == numWords) {
            printf("Unknown word: %s\n", word);
        }
    }
}

int main(int argc, char **argv) {
    if (argc!= 3) {
        printf("Usage: %s <dictionary> <text>\n", argv[0]);
        exit(1);
    }

    FILE *dict = fopen(argv[1], "r");
    if (dict == NULL) {
        printf("Error: Could not open dictionary file!\n");
        exit(1);
    }

    Word words[MAX_WORDS];
    int numWords;
    loadWords(words, &numWords, dict);
    fclose(dict);

    FILE *text = fopen(argv[2], "r");
    if (text == NULL) {
        printf("Error: Could not open text file!\n");
        exit(1);
    }

    char line[MAX_WORD_LENGTH];
    while (fgets(line, MAX_WORD_LENGTH, text)) {
        spellCheck(words, numWords, line);
    }

    fclose(text);

    return 0;
}