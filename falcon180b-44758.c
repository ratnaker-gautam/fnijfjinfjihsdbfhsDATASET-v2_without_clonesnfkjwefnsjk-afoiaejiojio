//Falcon-180B DATASET v1.0 Category: Spam Detection System ; Style: Alan Turing
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_WORDS 1000
#define MAX_WORD_LEN 20

struct word_t {
    char word[MAX_WORD_LEN];
    int count;
};

struct message_t {
    int num_words;
    struct word_t words[MAX_WORDS];
};

void add_word(struct message_t *msg, char *word) {
    int i;
    for (i = 0; i < msg->num_words; i++) {
        if (strcmp(msg->words[i].word, word) == 0) {
            msg->words[i].count++;
            return;
        }
    }
    if (msg->num_words >= MAX_WORDS) {
        printf("Error: Maximum number of words reached.\n");
        exit(1);
    }
    strcpy(msg->words[msg->num_words].word, word);
    msg->words[msg->num_words].count = 1;
    msg->num_words++;
}

int is_spam(struct message_t *msg) {
    int i, spam_count = 0;
    for (i = 0; i < msg->num_words; i++) {
        if (msg->words[i].count > 1) {
            spam_count++;
        }
    }
    return spam_count > (msg->num_words / 3);
}

int main() {
    char input[MAX_WORD_LEN];
    struct message_t msg = {0};
    while (fgets(input, MAX_WORD_LEN, stdin)!= NULL) {
        char *word = strtok(input, ",.?!;:");
        while (word!= NULL) {
            add_word(&msg, word);
            word = strtok(NULL, ",.?!;:");
        }
        if (is_spam(&msg)) {
            printf("Spam detected!\n");
        } else {
            printf("No spam detected.\n");
        }
        memset(&msg, 0, sizeof(msg));
    }
    return 0;
}