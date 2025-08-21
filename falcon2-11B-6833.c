//Falcon2-11B DATASET v1.0 Category: Spam Detection System ; Style: relaxed
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

// Function to check if a given string is a spam or not
int isSpam(char *str) {
    char *word = "spam";
    int count = 0;

    for (int i = 0; i < strlen(str); i++) {
        if (str[i] =='s' && str[i + 1] == 'p' && str[i + 2] == 'a' && str[i + 3] =='m') {
            count++;
        }
    }

    if (count > 0) {
        return 1;
    } else {
        return 0;
    }
}

// Function to check if the entire email is a spam or not
int isSpamEmail(char *email) {
    int spamCount = 0;

    for (int i = 0; i < strlen(email); i++) {
        if (isSpam(email + i) == 1) {
            spamCount++;
        }
    }

    if (spamCount > 0) {
        return 1;
    } else {
        return 0;
    }
}

// Main function
int main() {
    char email[256];

    printf("Enter an email address: ");
    fgets(email, sizeof(email), stdin);

    if (isSpamEmail(email) == 1) {
        printf("Spam detected!\n");
    } else {
        printf("No spam detected.\n");
    }

    return 0;
}