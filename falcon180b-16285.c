//Falcon-180B DATASET v1.0 Category: Spam Detection System ; Style: satisfied
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <ctype.h>

#define MAX_WORD_LENGTH 10
#define MAX_WORDS 1000
#define SPAM_THRESHOLD 0.5

typedef struct {
    char word[MAX_WORD_LENGTH];
    int count;
} WordCount;

typedef struct {
    WordCount words[MAX_WORDS];
    int numWords;
} WordBag;

void initWordBag(WordBag* bag) {
    memset(bag, 0, sizeof(WordBag));
}

void addWord(WordBag* bag, char* word) {
    int i;
    for (i = 0; i < bag->numWords; i++) {
        if (strcmp(bag->words[i].word, word) == 0) {
            bag->words[i].count++;
            return;
        }
    }
    if (bag->numWords >= MAX_WORDS) {
        printf("Error: Word bag is full.\n");
        exit(1);
    }
    strcpy(bag->words[bag->numWords].word, word);
    bag->words[bag->numWords].count = 1;
    bag->numWords++;
}

double getSpamProbability(WordBag* bag) {
    int i;
    double spamCount = 0;
    double totalCount = 0;
    for (i = 0; i < bag->numWords; i++) {
        if (bag->words[i].count > 1) {
            spamCount += bag->words[i].count;
        }
        totalCount += bag->words[i].count;
    }
    return (double)spamCount / totalCount;
}

int isSpam(WordBag* bag) {
    return getSpamProbability(bag) >= SPAM_THRESHOLD;
}

int main() {
    char input[1000];
    char* word;
    WordBag bag;
    initWordBag(&bag);
    while (fgets(input, sizeof(input), stdin)!= NULL) {
        word = strtok(input, ",.!?;:\"'");
        while (word!= NULL) {
            addWord(&bag, word);
            word = strtok(NULL, ",.!?;:\"'");
        }
    }
    if (isSpam(&bag)) {
        printf("The input is likely spam.\n");
    } else {
        printf("The input is likely not spam.\n");
    }
    return 0;
}