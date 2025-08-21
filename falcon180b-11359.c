//Falcon-180B DATASET v1.0 Category: Text Summarizer ; Style: interoperable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_WORDS 1000
#define MAX_WORD_LEN 50
#define MIN_SENTENCE_LEN 10
#define MAX_SENTENCE_LEN 100

typedef struct {
    char word[MAX_WORD_LEN + 1];
    int count;
} WordCount;

typedef struct {
    int numWords;
    WordCount words[MAX_WORDS];
} Sentence;

void readSentence(Sentence *sentence) {
    char ch;
    int i = 0;
    sentence->numWords = 0;
    while ((ch = fgetc(stdin))!= EOF) {
        if (isspace(ch)) {
            if (i > MIN_SENTENCE_LEN) {
                break;
            }
        } else {
            if (i >= MAX_SENTENCE_LEN) {
                break;
            }
            sentence->words[sentence->numWords++].word[i++] = tolower(ch);
        }
    }
    if (i > 0) {
        sentence->words[sentence->numWords].word[i] = '\0';
        sentence->numWords++;
    }
}

void countWords(Sentence *sentence) {
    int i;
    for (i = 0; i < sentence->numWords; i++) {
        WordCount *wordCount = &sentence->words[i];
        char *word = wordCount->word;
        int j;
        for (j = 0; j < strlen(word); j++) {
            if (isalpha(word[j])) {
                word[j] = toupper(word[j]);
            } else {
                word[j] = '\0';
            }
        }
        wordCount->count = 1;
    }
}

void printWords(Sentence *sentence) {
    int i;
    for (i = 0; i < sentence->numWords; i++) {
        WordCount *wordCount = &sentence->words[i];
        printf("%s: %d\n", wordCount->word, wordCount->count);
    }
}

int main() {
    Sentence sentence;
    printf("Enter a sentence:\n");
    readSentence(&sentence);
    countWords(&sentence);
    printWords(&sentence);
    return 0;
}