//Code Llama-13B DATASET v1.0 Category: Spam Detection System ; Style: post-apocalyptic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_MESSAGE_LENGTH 100
#define MAX_SENTENCE_LENGTH 20

typedef struct {
    char message[MAX_MESSAGE_LENGTH];
    int length;
} Message;

typedef struct {
    char sentence[MAX_SENTENCE_LENGTH];
    int length;
} Sentence;

void read_message(Message *message) {
    fgets(message->message, MAX_MESSAGE_LENGTH, stdin);
    message->length = strlen(message->message);
}

void read_sentence(Sentence *sentence) {
    fgets(sentence->sentence, MAX_SENTENCE_LENGTH, stdin);
    sentence->length = strlen(sentence->sentence);
}

void remove_punctuation(char *str) {
    char *p = str;
    while (*p) {
        if (!ispunct(*p)) {
            *str++ = *p;
        }
        p++;
    }
    *str = '\0';
}

int is_spam(char *message) {
    if (strstr(message, "viagra") != NULL) {
        return 1;
    }
    if (strstr(message, "cialis") != NULL) {
        return 1;
    }
    return 0;
}

int main() {
    Message message;
    Sentence sentence;
    char input[MAX_MESSAGE_LENGTH];

    read_message(&message);
    read_sentence(&sentence);

    remove_punctuation(message.message);
    remove_punctuation(sentence.sentence);

    if (is_spam(message.message) || is_spam(sentence.sentence)) {
        printf("Spam detected!\n");
    } else {
        printf("Message is clean.\n");
    }

    return 0;
}