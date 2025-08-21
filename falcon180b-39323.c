//Falcon-180B DATASET v1.0 Category: Spam Detection System ; Style: multiplayer
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_WORDS 1000
#define MAX_WORD_LENGTH 100

struct word_info {
    char word[MAX_WORD_LENGTH];
    int count;
};

struct message_info {
    char message[MAX_WORD_LENGTH * 10];
    int num_words;
    struct word_info words[MAX_WORDS];
};

void add_word(struct message_info *message, char *word) {
    int i;
    for (i = 0; i < message->num_words; i++) {
        if (strcmp(message->words[i].word, word) == 0) {
            message->words[i].count++;
            return;
        }
    }
    if (message->num_words >= MAX_WORDS) {
        printf("Error: too many words\n");
        exit(1);
    }
    strcpy(message->words[message->num_words].word, word);
    message->words[message->num_words].count = 1;
    message->num_words++;
}

int is_spam(struct message_info *message) {
    int i;
    int spam_count = 0;
    for (i = 0; i < message->num_words; i++) {
        if (message->words[i].count > 5) {
            spam_count++;
        }
    }
    return spam_count > 0;
}

void process_message(char *message_text) {
    char word[MAX_WORD_LENGTH];
    struct message_info msg;
    msg.num_words = 0;
    char *token = strtok(message_text, " ");
    while (token!= NULL) {
        strcpy(word, token);
        add_word(&msg, word);
        token = strtok(NULL, " ");
    }
    if (is_spam(&msg)) {
        printf("Spam detected\n");
    } else {
        printf("No spam detected\n");
    }
}

int main() {
    char message_text[MAX_WORD_LENGTH * 10];
    printf("Enter message: ");
    fgets(message_text, sizeof(message_text), stdin);
    process_message(message_text);
    return 0;
}