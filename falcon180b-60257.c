//Falcon-180B DATASET v1.0 Category: Ebook reader ; Style: romantic
#include <stdio.h>
#include <stdlib.h>
#include <ctype.h>
#include <string.h>

#define MAX_WORDS 1000
#define MAX_WORD_LEN 20
#define MAX_SENTENCES 100
#define MAX_SENTENCE_LEN 80

struct Sentence {
    char words[MAX_SENTENCE_LEN];
    int wordCount;
};

struct Word {
    char word[MAX_WORD_LEN];
    int count;
};

int main() {
    FILE *inputFile = fopen("example.txt", "r");
    if (inputFile == NULL) {
        printf("Error: Could not open input file.\n");
        return 1;
    }

    char sentence[MAX_SENTENCE_LEN];
    int wordCount = 0;
    struct Sentence sentences[MAX_SENTENCES];
    int sentenceCount = 0;
    struct Word words[MAX_WORDS];
    int wordCounts[MAX_WORDS];

    while (fgets(sentence, MAX_SENTENCE_LEN, inputFile)!= NULL) {
        int i = 0;
        while (i < strlen(sentence)) {
            if (isspace(sentence[i])) {
                sentence[i] = '\0';
                if (strlen(sentence) > MAX_WORD_LEN) {
                    printf("Error: Word is too long.\n");
                    return 1;
                }
                strcpy(words[wordCount].word, sentence);
                wordCounts[wordCount] = 1;
                wordCount++;
            } else {
                i++;
            }
        }
        if (sentenceCount >= MAX_SENTENCES) {
            printf("Error: Too many sentences.\n");
            return 1;
        }
        strcpy(sentences[sentenceCount].words, sentence);
        sentences[sentenceCount].wordCount = wordCount;
        sentenceCount++;
    }

    fclose(inputFile);

    int maxWordCount = 0;
    for (int i = 0; i < wordCount; i++) {
        if (wordCounts[i] > maxWordCount) {
            maxWordCount = wordCounts[i];
        }
    }

    printf("Most common word: %s\n", words[0].word);
    printf("Number of occurrences: %d\n", maxWordCount);

    for (int i = 0; i < sentenceCount; i++) {
        printf("Sentence %d: %s\n", i + 1, sentences[i].words);
        printf("Word count: %d\n", sentences[i].wordCount);
    }

    return 0;
}