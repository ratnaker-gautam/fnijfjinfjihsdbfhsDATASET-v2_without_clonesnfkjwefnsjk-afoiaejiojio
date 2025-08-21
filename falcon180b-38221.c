//Falcon-180B DATASET v1.0 Category: Spam Detection System ; Style: paranoid
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_WORD_LENGTH 100
#define MAX_WORDS 1000

int is_spam(char *message);

int main(int argc, char *argv[]) {
    char message[1000];
    printf("Enter the message to check for spam: ");
    fgets(message, sizeof(message), stdin);
    if (is_spam(message)) {
        printf("This message is spam.\n");
    } else {
        printf("This message is not spam.\n");
    }
    return 0;
}

int is_spam(char *message) {
    char *words[MAX_WORDS];
    int num_words = 0;
    char word[MAX_WORD_LENGTH];
    int i, j;
    char *p;

    // Count the number of words in the message
    p = strtok(message, " ");
    while (p!= NULL) {
        words[num_words] = p;
        num_words++;
        p = strtok(NULL, " ");
    }

    // Check if the message contains any spam words
    for (i = 0; i < num_words; i++) {
        for (j = 0; j < strlen(words[i]); j++) {
            if (!isalpha(words[i][j])) {
                words[i][j] = tolower(words[i][j]);
            }
        }
        if (strcmp(words[i], "viagra") == 0 || strcmp(words[i], "cialis") == 0 || strcmp(words[i], "levitra") == 0 || strcmp(words[i], "spam") == 0) {
            return 1;
        }
    }
    return 0;
}