//GPT-4o-mini DATASET v1.0 Category: Spam Detection System ; Style: complete
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_TEXT_LENGTH 1024
#define MAX_KEYWORDS 10
#define MAX_KEYWORD_LENGTH 20
#define THRESHOLD 3

typedef struct {
    char keywords[MAX_KEYWORDS][MAX_KEYWORD_LENGTH];
    int keyword_count;
} SpamDetector;

void initialize_spam_detector(SpamDetector *detector) {
    // Add some common spam keywords
    strcpy(detector->keywords[0], "free");
    strcpy(detector->keywords[1], "win");
    strcpy(detector->keywords[2], "winner");
    strcpy(detector->keywords[3], "credit");
    strcpy(detector->keywords[4], "cash");
    strcpy(detector->keywords[5], "earn");
    strcpy(detector->keywords[6], "urgent");
    strcpy(detector->keywords[7], "offer");
    strcpy(detector->keywords[8], "promo");
    strcpy(detector->keywords[9], "call");
    detector->keyword_count = 10;
}

int is_spam(const char *message, SpamDetector *detector) {
    int spam_count = 0;

    // Convert message to lowercase for case-insensitive comparison
    char lower_message[MAX_TEXT_LENGTH];
    for (int i = 0; message[i]; i++) {
        lower_message[i] = tolower(message[i]);
    }
    lower_message[strlen(message)] = '\0'; // Null terminate the string

    for (int i = 0; i < detector->keyword_count; i++) {
        if (strstr(lower_message, detector->keywords[i]) != NULL) {
            spam_count++;
        }
    }

    return spam_count >= THRESHOLD;
}

void get_input_message(char *message) {
    printf("Enter the message (max %d characters):\n", MAX_TEXT_LENGTH - 1);
    fgets(message, MAX_TEXT_LENGTH, stdin);

    // Remove the newline character from fgets
    message[strcspn(message, "\n")] = 0;
}

int main() {
    SpamDetector detector;
    initialize_spam_detector(&detector);

    char message[MAX_TEXT_LENGTH];

    get_input_message(message);

    if (is_spam(message, &detector)) {
        printf("Warning: This message is likely to be spam!\n");
    } else {
        printf("This message seems fine.\n");
    }

    return 0;
}