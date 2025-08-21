//GPT-4o-mini DATASET v1.0 Category: Spam Detection System ; Style: lively
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_MESSAGES 100
#define MAX_MESSAGE_LENGTH 512

typedef struct {
    char content[MAX_MESSAGE_LENGTH];
    int spamScore;
} Message;

int calculateSpamScore(const char *message) {
    int score = 0;
    
    // Define words that are usually considered spam
    const char *spamWords[] = {"free", "win", "winner", "cash", "prize", "click", "buy", "now", "urgent", "offer", NULL};
    
    // Count the occurrences of spam words
    for (int i = 0; spamWords[i] != NULL; i++) {
        const char *ptr = message;
        while ((ptr = strstr(ptr, spamWords[i])) != NULL) {
            score++;
            ptr += strlen(spamWords[i]);
        }
    }

    // Check for excessive use of exclamation marks
    const char *exclamPtr = message;
    while (*exclamPtr != '\0') {
        if (*exclamPtr == '!') score += 2; // Extra points for exclamations
        exclamPtr++;
    }

    // Check for the use of all uppercase letters
    int uppercaseCount = 0;
    while (*message != '\0') {
        if (isupper(*message)) uppercaseCount++;
        message++;
    }
    if (uppercaseCount > strlen(message) / 2) score += 3; // Too much shouting!

    return score;
}

void detectSpam(Message messages[], int count) {
    printf("Spam Detection Report:\n");
    printf("======================\n");

    for (int i = 0; i < count; i++) {
        messages[i].spamScore = calculateSpamScore(messages[i].content);
        printf("Message %d: Score: %d\n", i + 1, messages[i].spamScore);

        if (messages[i].spamScore > 5) {
            printf(">>> This message is SPAM!!\n");
        } else {
            printf(">>> This message seems fine!\n");
        }
        
        printf("-----------------------\n");
    }
}

void enterMessages(Message messages[], int *count) {
    char buffer[MAX_MESSAGE_LENGTH];

    printf("Enter up to %d messages (type 'END' to finish):\n", MAX_MESSAGES);
    while (*count < MAX_MESSAGES) {
        printf("Message #%d: ", *count + 1);
        fgets(buffer, MAX_MESSAGE_LENGTH, stdin);
        buffer[strcspn(buffer, "\n")] = 0; // Remove newline character

        if (strcmp(buffer, "END") == 0) {
            break;
        }

        strcpy(messages[*count].content, buffer);
        (*count)++;
    }
}

int main() {
    Message messages[MAX_MESSAGES];
    int count = 0;

    enterMessages(messages, &count);
    detectSpam(messages, count);
    
    printf("Thank you for using the Spam Detection System!\n");
    
    return 0;
}