//Falcon-180B DATASET v1.0 Category: Spam Detection System ; Style: surrealist
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

int is_spam(char *message);

int main() {
    char message[1000];
    printf("Enter a message: ");
    fgets(message, sizeof(message), stdin);
    if (is_spam(message)) {
        printf("Message is spam.\n");
    } else {
        printf("Message is not spam.\n");
    }
    return 0;
}

int is_spam(char *message) {
    int spam_count = 0;
    int word_count = 0;
    char *word;
    char *spam_words[] = {"viagra", "cialis", "earn money", "free", "opportunity", "investment", "discount"};
    char *punctuations = "!@#$%^&*()_+-=[]{}|;:,.<>? ";

    word = strtok(message, " ");
    while (word!= NULL) {
        word_count++;
        if (strcspn(word, punctuations) == strlen(word)) {
            continue;
        }
        int i;
        for (i = 0; i < sizeof(spam_words) / sizeof(spam_words[0]); i++) {
            if (strstr(word, spam_words[i])!= NULL) {
                spam_count++;
                break;
            }
        }
        if (i == sizeof(spam_words) / sizeof(spam_words[0])) {
            if (strlen(word) > 5 && strcmp(word, "unsubscribe")!= 0) {
                spam_count++;
            }
        }
        word = strtok(NULL, " ");
    }

    if (spam_count > 0 && word_count > 0) {
        return 1;
    } else {
        return 0;
    }
}