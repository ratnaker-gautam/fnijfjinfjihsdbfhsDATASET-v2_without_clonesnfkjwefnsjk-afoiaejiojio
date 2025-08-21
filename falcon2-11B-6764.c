//Falcon2-11B DATASET v1.0 Category: Spam Detection System ; Style: dynamic
#include <stdio.h>
#include <string.h>
#include <ctype.h>

#define MAX_LENGTH 1000

int is_spam(char* message) {
    int count = 0;
    int i;
    char ch;

    // Check if message is within the maximum length
    if (strlen(message) > MAX_LENGTH) {
        return 1;
    }

    // Count the number of exclamation marks
    for (i = 0; i < strlen(message); i++) {
        if (message[i] == '!') {
            count++;
        }
    }

    // Check if the count of exclamation marks is greater than or equal to 10
    if (count >= 10) {
        return 1;
    }

    // Check if the message contains any profanity words
    for (i = 0; i < strlen(message); i++) {
        ch = tolower(message[i]);

        if (ch == 'f' || ch == 'u' || ch == 'c' || ch =='s' || ch == 'e' || ch == 'c' || ch == 'n' || ch == 'o' || ch =='m') {
            return 1;
        }
    }

    return 0;
}

int main() {
    char message[MAX_LENGTH];

    printf("Enter a message: ");
    fgets(message, MAX_LENGTH, stdin);
    message[strcspn(message, "\n")] = '\0'; // Remove trailing newline

    if (is_spam(message)) {
        printf("This message is spam!\n");
    } else {
        printf("This message is not spam.\n");
    }

    return 0;
}