//Falcon-180B DATASET v1.0 Category: Spam Detection System ; Style: automated
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_WORD_LENGTH 20
#define MAX_MESSAGE_LENGTH 500
#define MAX_NUM_WORDS 100
#define MAX_NUM_SPAM_WORDS 10

typedef struct {
    char word[MAX_WORD_LENGTH];
    int count;
} WordCount;

typedef struct {
    char message[MAX_MESSAGE_LENGTH];
    int numWords;
    WordCount words[MAX_NUM_WORDS];
} Message;

void initMessage(Message* message) {
    message->numWords = 0;
    memset(message->words, 0, sizeof(WordCount) * MAX_NUM_WORDS);
}

int compareWords(const void* a, const void* b) {
    const WordCount* wordA = (const WordCount*)a;
    const WordCount* wordB = (const WordCount*)b;
    return wordB->count - wordA->count;
}

void addWord(Message* message, const char* word) {
    int i;
    for (i = 0; i < message->numWords; i++) {
        if (strcmp(message->words[i].word, word) == 0) {
            message->words[i].count++;
            return;
        }
    }
    if (message->numWords >= MAX_NUM_WORDS) {
        printf("Error: Too many words in message.\n");
        exit(1);
    }
    strcpy(message->words[message->numWords].word, word);
    message->words[message->numWords].count = 1;
    message->numWords++;
}

int isSpam(Message* message) {
    int i;
    int numSpamWords = 0;
    for (i = 0; i < message->numWords; i++) {
        if (message->words[i].count >= 2) {
            numSpamWords++;
        }
    }
    return numSpamWords >= MAX_NUM_SPAM_WORDS;
}

int main() {
    Message message;
    initMessage(&message);
    char word[MAX_WORD_LENGTH];
    while (fgets(word, MAX_WORD_LENGTH, stdin)!= NULL) {
        addWord(&message, word);
    }
    if (isSpam(&message)) {
        printf("Message is spam.\n");
    } else {
        printf("Message is not spam.\n");
    }
    return 0;
}