//Falcon-180B DATASET v1.0 Category: Spell checking ; Style: artistic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_WORDS 100000
#define MAX_WORD_LENGTH 30

struct word {
    char word[MAX_WORD_LENGTH];
    int count;
};

int compare(const void *a, const void *b) {
    struct word *wordA = (struct word *) a;
    struct word *wordB = (struct word *) b;

    return strcmp(wordA->word, wordB->word);
}

int main() {
    FILE *dictionary;
    char line[MAX_WORD_LENGTH];
    struct word words[MAX_WORDS];
    int numWords = 0;
    int i;

    dictionary = fopen("dictionary.txt", "r");

    if (dictionary == NULL) {
        printf("Error: Could not open dictionary file.\n");
        exit(1);
    }

    while (fgets(line, MAX_WORD_LENGTH, dictionary)!= NULL) {
        line[strcspn(line, "\n")] = '\0'; // Remove newline character

        if (strlen(line) > 0) {
            numWords++;

            if (numWords == MAX_WORDS) {
                printf("Error: Dictionary file is too large.\n");
                exit(1);
            }

            words[numWords - 1].word[0] = toupper(line[0]);
            strcpy(&words[numWords - 1].word[1], &line[1]);
            words[numWords - 1].count = 0;
        }
    }

    fclose(dictionary);

    char sentence[MAX_WORD_LENGTH];
    printf("Enter a sentence to spell check: ");
    fgets(sentence, MAX_WORD_LENGTH, stdin);

    sentence[strcspn(sentence, "\n")] = '\0'; // Remove newline character

    int totalWords = 0;
    int misspelledWords = 0;

    char *token = strtok(sentence, " ");

    while (token!= NULL) {
        totalWords++;

        int found = 0;

        for (i = 0; i < numWords; i++) {
            if (strcmp(token, words[i].word) == 0) {
                words[i].count++;
                found = 1;
                break;
            }
        }

        if (!found) {
            misspelledWords++;
        }

        token = strtok(NULL, " ");
    }

    qsort(words, numWords, sizeof(struct word), compare);

    printf("Total words: %d\n", totalWords);
    printf("Misspelled words: %d\n", misspelledWords);

    for (i = 0; i < numWords; i++) {
        printf("%s: %d\n", words[i].word, words[i].count);
    }

    return 0;
}