//Falcon2-11B DATASET v1.0 Category: Spam Detection System ; Style: medieval
#include <stdio.h>
#include <ctype.h>
#include <string.h>

#define MAX_MESSAGE_LENGTH 1000
#define MAX_WORDS_IN_MESSAGE 100

typedef struct {
    char word[MAX_MESSAGE_LENGTH];
    int frequency;
} word_t;

word_t words[MAX_WORDS_IN_MESSAGE];
int num_words = 0;

int main() {
    char message[MAX_MESSAGE_LENGTH];
    int message_length = 0;

    printf("Enter a message: ");
    fgets(message, MAX_MESSAGE_LENGTH, stdin);
    message_length = strlen(message);

    if (message_length > MAX_MESSAGE_LENGTH) {
        printf("Message too long!\n");
        return 1;
    }

    char *word_ptr = strtok(message, " \n");

    while (word_ptr!= NULL) {
        if (strlen(word_ptr) > 0) {
            strcpy(words[num_words].word, word_ptr);
            words[num_words].frequency = 1;
            num_words++;
        }
        word_ptr = strtok(NULL, " \n");
    }

    printf("The message contains %d words.\n", num_words);

    int spam_count = 0;
    for (int i = 0; i < num_words; i++) {
        if (strstr(words[i].word, "buy") ||
            strstr(words[i].word, "free") ||
            strstr(words[i].word, "offer") ||
            strstr(words[i].word, "win")) {
            spam_count++;
        }
    }

    printf("The message is %s.\n", (spam_count > 0)? "spam" : "not spam");

    return 0;
}