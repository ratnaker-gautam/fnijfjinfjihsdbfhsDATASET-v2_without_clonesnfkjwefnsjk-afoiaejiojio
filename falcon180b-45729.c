//Falcon-180B DATASET v1.0 Category: Data structures visualization ; Style: immersive
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_WORDS 1000

typedef struct {
    char word[100];
    int frequency;
} WordFrequency;

int compareWords(const void *a, const void *b) {
    WordFrequency *word1 = (WordFrequency *) a;
    WordFrequency *word2 = (WordFrequency *) b;
    return strcmp(word1->word, word2->word);
}

int main() {
    char input[1000];
    char word[100];
    char *token;
    int i = 0;
    int frequency = 0;
    WordFrequency words[MAX_WORDS];

    printf("Enter a string: ");
    fgets(input, sizeof(input), stdin);
    input[strcspn(input, "\n")] = '\0'; // Remove newline character

    token = strtok(input, " ");
    while (token!= NULL) {
        strcpy(word, token);
        for (int j = 0; j < i; j++) {
            if (strcmp(word, words[j].word) == 0) {
                frequency++;
                break;
            }
        }
        if (frequency == 0) {
            strcpy(words[i].word, word);
            frequency = 1;
            i++;
        }
        token = strtok(NULL, " ");
    }

    qsort(words, i, sizeof(WordFrequency), compareWords);

    printf("Word\t\tFrequency\n");
    for (int j = 0; j < i; j++) {
        printf("%s\t\t%d\n", words[j].word, words[j].frequency);
    }

    return 0;
}