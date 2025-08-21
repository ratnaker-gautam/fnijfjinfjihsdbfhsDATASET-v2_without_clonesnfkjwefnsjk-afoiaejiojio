//Falcon-180B DATASET v1.0 Category: Spam Detection System ; Style: happy
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define TRUE 1
#define FALSE 0
#define MAX_WORDS 1000
#define MIN_WORD_LENGTH 3
#define MAX_WORD_LENGTH 50
#define MIN_MESSAGE_LENGTH 10
#define MAX_MESSAGE_LENGTH 1000

typedef struct {
    char word[MAX_WORD_LENGTH];
    int count;
} Word;

typedef struct {
    Word words[MAX_WORDS];
    int num_words;
} Message;

void InitializeWords(Message *message) {
    int i;
    for (i = 0; i < MAX_WORDS; i++) {
        message->words[i].count = 0;
        strcpy(message->words[i].word, "");
    }
    message->num_words = 0;
}

void AddWord(Message *message, char *word) {
    int i;
    for (i = 0; i < message->num_words; i++) {
        if (strcmp(message->words[i].word, word) == 0) {
            message->words[i].count++;
            return;
        }
    }
    if (message->num_words >= MAX_WORDS) {
        return;
    }
    strcpy(message->words[message->num_words].word, word);
    message->words[message->num_words].count = 1;
    message->num_words++;
}

int IsSpam(Message *message) {
    int i;
    int num_spam_words = 0;
    for (i = 0; i < message->num_words; i++) {
        if (message->words[i].count >= 2) {
            num_spam_words++;
        }
    }
    if (num_spam_words >= 3) {
        return TRUE;
    } else {
        return FALSE;
    }
}

int main() {
    char message[MAX_MESSAGE_LENGTH];
    char word[MAX_WORD_LENGTH];
    Message msg;
    InitializeWords(&msg);
    printf("Enter a message: ");
    fgets(message, MAX_MESSAGE_LENGTH, stdin);
    char *token = strtok(message, " \t\n\r\f\v,.?!;:");
    while (token!= NULL) {
        if (strlen(token) >= MIN_WORD_LENGTH && strlen(token) <= MAX_WORD_LENGTH) {
            AddWord(&msg, token);
        }
        token = strtok(NULL, " \t\n\r\f\v,.?!;:");
    }
    if (IsSpam(&msg)) {
        printf("This message is spam.\n");
    } else {
        printf("This message is not spam.\n");
    }
    return 0;
}