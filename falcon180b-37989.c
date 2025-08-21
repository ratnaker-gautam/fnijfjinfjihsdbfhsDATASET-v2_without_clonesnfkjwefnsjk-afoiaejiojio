//Falcon-180B DATASET v1.0 Category: Word Frequency Counter ; Style: careful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_WORD_LENGTH 50
#define MAX_WORDS 1000000

typedef struct {
    char word[MAX_WORD_LENGTH];
    int frequency;
} WordFrequency;

int compareWords(const void *a, const void *b) {
    WordFrequency *word1 = (WordFrequency *)a;
    WordFrequency *word2 = (WordFrequency *)b;

    return strcmp(word1->word, word2->word);
}

void countWords(char *text) {
    char *word = strtok(text, " \t\n\r\f\v,.?!;:");
    WordFrequency *wordFrequencyArray = malloc(MAX_WORDS * sizeof(WordFrequency));
    int numWords = 0;

    while (word!= NULL) {
        int wordLength = strlen(word);

        if (wordLength > 0 && wordLength <= MAX_WORD_LENGTH) {
            for (int i = 0; i < wordLength; i++) {
                if (!isalpha(word[i])) {
                    word[i] = '\0';
                    wordLength = strlen(word);
                    break;
                }
            }

            WordFrequency *wordFrequency = malloc(sizeof(WordFrequency));
            strcpy(wordFrequency->word, word);
            wordFrequency->frequency = 1;

            int index = 0;
            while (index < numWords && strcmp(wordFrequencyArray[index].word, word)!= 0) {
                index++;
            }

            if (index == numWords) {
                numWords++;
            }

            wordFrequencyArray[index] = *wordFrequency;
            free(wordFrequency);
        }

        word = strtok(NULL, " \t\n\r\f\v,.?!;:");
    }

    qsort(wordFrequencyArray, numWords, sizeof(WordFrequency), compareWords);

    for (int i = 0; i < numWords; i++) {
        printf("%s: %d\n", wordFrequencyArray[i].word, wordFrequencyArray[i].frequency);
    }

    free(wordFrequencyArray);
}

int main() {
    char text[1000000];

    printf("Enter text: ");
    fgets(text, sizeof(text), stdin);

    countWords(text);

    return 0;
}