//Falcon-180B DATASET v1.0 Category: Spell checking ; Style: rigorous
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <stdbool.h>

#define MAX_WORDS 1000
#define MAX_WORD_LENGTH 20

typedef struct {
    char word[MAX_WORD_LENGTH];
    bool is_correct;
} WordInfo;

int main() {
    FILE *file;
    char line[100];
    char *word;
    char *delim = ",.?!;:";
    int num_words = 0;
    WordInfo words[MAX_WORDS];

    file = fopen("input.txt", "r");
    if (file == NULL) {
        printf("Error: could not open input file.\n");
        return 1;
    }

    while (fgets(line, 100, file)!= NULL) {
        word = strtok(line, delim);
        while (word!= NULL) {
            if (num_words >= MAX_WORDS) {
                printf("Error: too many words in input file.\n");
                fclose(file);
                return 1;
            }

            strcpy(words[num_words].word, word);
            words[num_words].is_correct = true;

            num_words++;

            word = strtok(NULL, delim);
        }
    }

    fclose(file);

    int num_incorrect_words = 0;

    for (int i = 0; i < num_words; i++) {
        bool is_correct = false;
        for (int j = 0; j < strlen(words[i].word); j++) {
            if (isalpha(words[i].word[j])) {
                is_correct = true;
                break;
            }
        }

        if (!is_correct) {
            printf("Incorrect word: %s\n", words[i].word);
            num_incorrect_words++;
        }
    }

    printf("Total number of words: %d\n", num_words);
    printf("Number of incorrect words: %d\n", num_incorrect_words);

    return 0;
}