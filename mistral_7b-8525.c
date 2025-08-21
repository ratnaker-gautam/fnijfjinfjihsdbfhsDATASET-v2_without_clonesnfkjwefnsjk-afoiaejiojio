//MISTRAL-7B DATASET v1.0 Category: Spam Detection System ; Style: scalable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_MESSAGE_LENGTH 1000
#define NUM_KEYWORDS 5

char *keywords[NUM_KEYWORDS] = {"viagra", "free", "money", "prize", "offer"};

int main() {
    char message[MAX_MESSAGE_LENGTH];
    int num_keywords_found = 0;
    int message_length = 0;
    double spam_score = 0.0;

    printf("Enter message: ");
    fgets(message, MAX_MESSAGE_LENGTH, stdin);

    message_length = strlen(message);

    for (int i = 0; i < NUM_KEYWORDS; i++) {
        int keyword_index = 0;
        while (message[keyword_index] != '\0' && message[keyword_index] != ' ') {
            if (strncmp(&message[keyword_index], keywords[i], strlen(keywords[i])) == 0) {
                num_keywords_found++;
                break;
            }
            keyword_index++;
        }
    }

    // Add length penalty if message is too long
    if (message_length > MAX_MESSAGE_LENGTH * 0.7) {
        spam_score += 0.1 * (message_length - MAX_MESSAGE_LENGTH * 0.7);
    }

    // Determine spam score based on number of keywords found and message length
    if (num_keywords_found > 1) {
        spam_score += num_keywords_found * 0.5;
    }

    printf("Spam score: %f\n", spam_score);

    if (spam_score > 0.5) {
        printf("This message is likely spam.\n");
    } else {
        printf("This message is not likely spam.\n");
    }

    return 0;
}