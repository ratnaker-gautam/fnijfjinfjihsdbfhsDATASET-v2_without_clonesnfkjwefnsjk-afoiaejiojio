//Falcon-180B DATASET v1.0 Category: Word Count Tool ; Style: thoughtful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_WORD_LENGTH 50
#define MAX_SENTENCE_LENGTH 100
#define MAX_FILE_SIZE 1000000

typedef struct {
    char word[MAX_WORD_LENGTH];
    int count;
} WordCount;

int compareWords(const void *a, const void *b) {
    WordCount *wordA = (WordCount *)a;
    WordCount *wordB = (WordCount *)b;

    return strcmp(wordA->word, wordB->word);
}

void countWords(char* sentence, int sentenceLength, WordCount* wordCounts, int numWords) {
    char* word = strtok(sentence, " ");
    while (word!= NULL) {
        int i;
        for (i = 0; i < numWords; i++) {
            if (strcmp(word, wordCounts[i].word) == 0) {
                wordCounts[i].count++;
                break;
            }
        }
        if (i == numWords) {
            WordCount newWord;
            strncpy(newWord.word, word, MAX_WORD_LENGTH);
            newWord.word[MAX_WORD_LENGTH - 1] = '\0';
            newWord.count = 1;
            wordCounts[numWords] = newWord;
            numWords++;
        }
        word = strtok(NULL, " ");
    }
}

void printWordCounts(WordCount* wordCounts, int numWords) {
    qsort(wordCounts, numWords, sizeof(WordCount), compareWords);
    for (int i = 0; i < numWords; i++) {
        printf("%s: %d\n", wordCounts[i].word, wordCounts[i].count);
    }
}

int main(int argc, char* argv[]) {
    if (argc!= 2) {
        printf("Usage: %s <filename>\n", argv[0]);
        return 1;
    }

    FILE* file = fopen(argv[1], "r");
    if (file == NULL) {
        printf("Error opening file.\n");
        return 1;
    }

    char sentence[MAX_SENTENCE_LENGTH];
    WordCount wordCounts[MAX_WORD_LENGTH];
    int numWords = 0;

    while (fgets(sentence, MAX_SENTENCE_LENGTH, file)!= NULL) {
        int sentenceLength = strlen(sentence);
        if (sentenceLength > MAX_SENTENCE_LENGTH) {
            printf("Sentence too long.\n");
            fclose(file);
            return 1;
        }
        countWords(sentence, sentenceLength, wordCounts, numWords);
    }

    fclose(file);
    printWordCounts(wordCounts, numWords);

    return 0;
}