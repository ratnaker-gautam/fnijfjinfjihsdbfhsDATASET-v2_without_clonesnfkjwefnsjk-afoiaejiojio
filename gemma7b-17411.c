//Gemma-7B DATASET v1.0 Category: Spam Detection System ; Style: funny
#include <stdio.h>
#include <string.h>

int main() {
    char str[1000];
    printf("Enter a message: ");
    fgets(str, 1000, stdin);

    // Check for common spam words
    char *spam_words[] = {"free", "lottery", "miracle", "miracle", "prize", "vacation"};
    int i = 0;
    for (i = 0; i < 6; i++) {
        if (strstr(str, spam_words[i]) != NULL) {
            printf("WARNING: Your message contains spam words!\n");
            return 1;
        }
    }

    // Check for suspicious syntax
    if (str[0] == '$' || str[0] == '#' || str[0] == '@') {
        printf("WARNING: Your message contains suspicious syntax!\n");
        return 1;
    }

    // Check for excessive exclamation marks
    int exclamation_marks = 0;
    for (i = 0; str[i] != '\0'; i++) {
        if (str[i] == '!') {
            exclamation_marks++;
        }
    }
    if (exclamation_marks > 5) {
        printf("WARNING: Your message contains too many exclamation marks!\n");
        return 1;
    }

    // Check for canned phrases
    char * canned_phrases[] = {"You've won!", "Congratulations!", "Get rich quick!"};
    for (i = 0; i < 3; i++) {
        if (strstr(str, canned_phrases[i]) != NULL) {
            printf("WARNING: Your message contains a canned phrase!\n");
            return 1;
        }
    }

    // If no spam words, suspicious syntax, or excessive exclamation marks are found, print a message
    printf("Your message is clean!\n");

    return 0;
}