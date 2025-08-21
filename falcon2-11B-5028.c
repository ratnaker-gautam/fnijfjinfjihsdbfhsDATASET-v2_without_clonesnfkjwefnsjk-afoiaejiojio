//Falcon2-11B DATASET v1.0 Category: Spam Detection System ; Style: interoperable
#include <stdio.h>
#include <ctype.h>
#include <stdlib.h>
#include <string.h>

#define MAX_MESSAGE_LENGTH 1000
#define MAX_WORD_LENGTH 50

int main() {
    char message[MAX_MESSAGE_LENGTH];
    int length = 0;

    printf("Enter a message: ");
    fgets(message, MAX_MESSAGE_LENGTH, stdin);

    message[strcspn(message, "\n")] = '\0'; // remove the trailing newline character

    char words[MAX_MESSAGE_LENGTH][MAX_WORD_LENGTH];
    int numWords = 0;

    int i = 0;
    while (message[i]!= '\0') {
        if (isalpha(message[i])) {
            int j = 0;
            while (message[i+j]!= '\0' && isalpha(message[i+j])) {
                words[numWords][j] = message[i+j];
                j++;
            }
            words[numWords][j] = '\0';
            numWords++;
        }
        i++;
    }

    char email[MAX_MESSAGE_LENGTH][MAX_WORD_LENGTH];
    int numEmails = 0;

    for (int k = 0; k < numWords; k++) {
        if (strstr(words[k], "@")!= NULL) {
            int j = 0;
            while (words[k][j]!= '@' && words[k][j]!= '\0') {
                email[numEmails][j] = words[k][j];
                j++;
            }
            email[numEmails][j] = '\0';
            numEmails++;
        }
    }

    if (numEmails >= 2) {
        printf("Spam detected!\n");
    } else {
        printf("No spam detected.\n");
    }

    return 0;
}