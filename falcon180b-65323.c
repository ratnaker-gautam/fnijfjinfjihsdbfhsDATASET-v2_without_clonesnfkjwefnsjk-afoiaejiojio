//Falcon-180B DATASET v1.0 Category: Browser Plugin ; Style: accurate
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_WORD_LENGTH 100
#define MAX_SENTENCE_LENGTH 1000
#define MAX_NUM_WORDS 1000

typedef struct {
    char word[MAX_WORD_LENGTH];
    int count;
} WordCount;

typedef struct {
    char sentence[MAX_SENTENCE_LENGTH];
    int numWords;
    WordCount words[MAX_NUM_WORDS];
} Sentence;

int main() {
    char input[MAX_SENTENCE_LENGTH];
    Sentence sentence;
    int i, j, numWords = 0;
    WordCount word;

    printf("Enter a sentence: ");
    fgets(input, MAX_SENTENCE_LENGTH, stdin);

    sentence.numWords = 0;
    sentence.sentence[0] = '\0';

    for (i = 0; i < strlen(input); i++) {
        if (isspace(input[i])) {
            if (numWords > 0) {
                strcat(sentence.sentence, " ");
            }
        } else if (numWords < MAX_NUM_WORDS) {
            word.word[0] = tolower(input[i]);
            word.count = 1;
            strcat(sentence.sentence, word.word);
            strcat(sentence.sentence, " ");
            numWords++;
        }
    }

    for (i = 0; i < numWords; i++) {
        for (j = i + 1; j < numWords; j++) {
            if (strcmp(sentence.words[i].word, sentence.words[j].word) > 0) {
                WordCount temp = sentence.words[i];
                sentence.words[i] = sentence.words[j];
                sentence.words[j] = temp;
            }
        }
    }

    printf("The sentence is: %s\n", sentence.sentence);

    for (i = 0; i < numWords; i++) {
        printf("The word '%s' appears %d times.\n", sentence.words[i].word, sentence.words[i].count);
    }

    return 0;
}