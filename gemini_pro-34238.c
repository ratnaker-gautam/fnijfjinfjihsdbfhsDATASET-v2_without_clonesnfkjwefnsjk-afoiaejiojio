//GEMINI-pro DATASET v1.0 Category: Spam Detection System ; Style: standalone
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_KEYWORDS 100
#define MAX_KEYWORDS_LEN 30

// List of known spam keywords
char *keywords[MAX_KEYWORDS] = {
    "free",
    "money",
    "win",
    "prize",
    "offer",
    "click",
    "now",
    "limited",
    "urgent",
    "exclusive",
    // Add more keywords here...
};

// Function to check if a string contains any spam keywords
int is_spam(char *str) {
    int i, j;

    for (i = 0; i < MAX_KEYWORDS; i++) {
        int len = strlen(keywords[i]);
        for (j = 0; j < strlen(str) - len + 1; j++) {
            if (!strncmp(str + j, keywords[i], len)) {
                return 1;
            }
        }
    }

    return 0;
}

// Function to test the spam detection system
int main() {
    char *emails[] = {
        "Dear customer, you have won a free prize!",
        "Click here to claim your exclusive offer!",
        "Limited time offer: Win a free iPhone!",
        "Urgent: Your account has been compromised!",
        "Congratulations! You have been selected for a special prize.",
        // Add more email examples here...
    };

    int i, is_spam_flag;

    for (i = 0; i < sizeof(emails) / sizeof(emails[0]); i++) {
        is_spam_flag = is_spam(emails[i]);
        if (is_spam_flag) {
            printf("Email %d is spam.\n", i + 1);
        } else {
            printf("Email %d is not spam.\n", i + 1);
        }
    }

    return 0;
}