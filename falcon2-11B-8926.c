//Falcon2-11B DATASET v1.0 Category: Spam Detection System ; Style: inquisitive
#include <stdio.h>
#include <string.h>

// Function to detect spam emails
void detect_spam(char *email) {
    int spam_score = 0;

    // Check for spam keywords
    if (strstr(email, "buy now")!= NULL ||
        strstr(email, "free trial")!= NULL ||
        strstr(email, "limited time offer")!= NULL ||
        strstr(email, "act now")!= NULL) {
        spam_score++;
    }

    // Check for spam patterns
    if (strstr(email, "earn $$$")!= NULL ||
        strstr(email, "click here")!= NULL ||
        strstr(email, "get rich quick")!= NULL ||
        strstr(email, "make money fast")!= NULL) {
        spam_score++;
    }

    // Check for spam sender
    if (strstr(email, "noreply")!= NULL ||
        strstr(email, "noreply@")!= NULL ||
        strstr(email, "noreply.com")!= NULL) {
        spam_score++;
    }

    // Check for spam subject
    if (strstr(email, "you've won")!= NULL ||
        strstr(email, "claim your prize")!= NULL ||
        strstr(email, "congratulations")!= NULL ||
        strstr(email, "don't miss out")!= NULL) {
        spam_score++;
    }

    // Check for spam attachments
    if (strstr(email, ".exe")!= NULL ||
        strstr(email, ".dll")!= NULL ||
        strstr(email, ".js")!= NULL ||
        strstr(email, ".bat")!= NULL) {
        spam_score++;
    }

    // Print the spam score
    printf("Spam score: %d\n", spam_score);
}

int main() {
    char email[100];
    printf("Enter an email address: ");
    fgets(email, sizeof(email), stdin);

    // Detect spam
    detect_spam(email);

    return 0;
}