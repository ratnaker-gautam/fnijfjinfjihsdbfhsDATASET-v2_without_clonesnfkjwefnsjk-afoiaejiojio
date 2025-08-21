//Code Llama-13B DATASET v1.0 Category: Spam Detection System ; Style: puzzling
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_MESSAGE_LENGTH 100

typedef struct {
    char message[MAX_MESSAGE_LENGTH];
    int message_length;
} Message;

typedef struct {
    char word[MAX_MESSAGE_LENGTH];
    int word_length;
} Word;

void read_message(Message *message) {
    printf("Enter a message: ");
    fgets(message->message, MAX_MESSAGE_LENGTH, stdin);
    message->message_length = strlen(message->message);
}

void split_message(Message *message, Word *words) {
    char *token;
    int i = 0;
    token = strtok(message->message, " ");
    while (token != NULL) {
        strcpy(words[i].word, token);
        words[i].word_length = strlen(words[i].word);
        token = strtok(NULL, " ");
        i++;
    }
}

void check_words(Word *words, int num_words) {
    int i, j;
    for (i = 0; i < num_words - 1; i++) {
        for (j = i + 1; j < num_words; j++) {
            if (words[i].word_length == words[j].word_length &&
                strcmp(words[i].word, words[j].word) == 0) {
                printf("Duplicate word found: %s\n", words[i].word);
            }
        }
    }
}

int main() {
    Message message;
    Word words[MAX_MESSAGE_LENGTH];
    int num_words = 0;

    read_message(&message);
    split_message(&message, words);
    num_words = message.message_length;
    check_words(words, num_words);

    return 0;
}