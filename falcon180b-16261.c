//Falcon-180B DATASET v1.0 Category: Spam Detection System ; Style: minimalist
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_WORDS 10000
#define MIN_WORD_LENGTH 3
#define MAX_WORD_LENGTH 30
#define MIN_MESSAGE_LENGTH 10
#define MAX_MESSAGE_LENGTH 1000
#define THRESHOLD 0.5

typedef struct {
    char word[MAX_WORD_LENGTH];
    int count;
} WordCount;

typedef struct {
    WordCount words[MAX_WORDS];
    int totalWords;
} Message;

int isValidWord(char* word) {
    int length = strlen(word);
    if (length < MIN_WORD_LENGTH || length > MAX_WORD_LENGTH) {
        return 0;
    }

    for (int i = 0; i < length; i++) {
        if (!isalpha(word[i])) {
            return 0;
        }
    }

    return 1;
}

void addWord(Message* message, char* word) {
    for (int i = 0; i < message->totalWords; i++) {
        if (strcmp(message->words[i].word, word) == 0) {
            message->words[i].count++;
            return;
        }
    }

    if (message->totalWords >= MAX_WORDS) {
        return;
    }

    strcpy(message->words[message->totalWords].word, word);
    message->words[message->totalWords].count = 1;
    message->totalWords++;
}

int isSpam(Message* message) {
    int spamWords = 0;
    int totalWords = 0;

    for (int i = 0; i < message->totalWords; i++) {
        if (message->words[i].count >= THRESHOLD * message->totalWords) {
            spamWords++;
        }
        totalWords += message->words[i].count;
    }

    return (float)spamWords / totalWords >= THRESHOLD;
}

int main() {
    Message message;
    message.totalWords = 0;

    char input[MAX_MESSAGE_LENGTH];
    printf("Enter message: ");
    fgets(input, MAX_MESSAGE_LENGTH, stdin);

    char* word = strtok(input, ",.!?;:");
    while (word!= NULL) {
        if (isValidWord(word)) {
            addWord(&message, word);
        }
        word = strtok(NULL, ",.!?;:");
    }

    if (isSpam(&message)) {
        printf("Spam detected!\n");
    } else {
        printf("No spam detected.\n");
    }

    return 0;
}