//Falcon-180B DATASET v1.0 Category: Word Frequency Counter ; Style: active
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_WORD_LENGTH 100
#define MAX_WORDS 10000

struct WordFrequency {
    char word[MAX_WORD_LENGTH];
    int frequency;
};

struct WordFrequency words[MAX_WORDS];
int numWords = 0;

void addWord(const char* word) {
    if (numWords >= MAX_WORDS) {
        printf("Error: maximum number of words reached.\n");
        return;
    }

    int length = strlen(word);
    if (length >= MAX_WORD_LENGTH) {
        printf("Error: word too long.\n");
        return;
    }

    strcpy(words[numWords].word, word);
    words[numWords].frequency = 1;
    numWords++;
}

void printWords() {
    for (int i = 0; i < numWords; i++) {
        printf("%s: %d\n", words[i].word, words[i].frequency);
    }
}

int main() {
    char line[1000];
    while (fgets(line, sizeof(line), stdin)!= NULL) {
        char* wordStart = line;
        while (*wordStart!= '\0' && isspace(*wordStart)) {
            wordStart++;
        }

        char* wordEnd = wordStart;
        while (*wordEnd!= '\0' &&!isspace(*wordEnd)) {
            wordEnd++;
        }

        if (wordStart!= wordEnd) {
            addWord(wordStart);
        }
    }

    printWords();

    return 0;
}