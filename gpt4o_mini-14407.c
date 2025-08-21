//GPT-4o-mini DATASET v1.0 Category: Spam Detection System ; Style: visionary
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_MESSAGES 100
#define MAX_LENGTH 256
#define THRESHOLD 5

typedef struct {
    char message[MAX_LENGTH];
    int spam_score;
} Message;

void convert_to_lowercase(char *str) {
    for (int i = 0; str[i]; i++) {
        str[i] = tolower(str[i]);
    }
}

int calculate_spam_score(const char *message) {
    int score = 0;
    const char *spam_keywords[] = {
        "free", "win", "winner", "cash", "prize",
        "click", "buy now", "limited time", "urgent", "act now"
    };
    const int num_keywords = sizeof(spam_keywords) / sizeof(spam_keywords[0]);

    for (int i = 0; i < num_keywords; i++) {
        if (strstr(message, spam_keywords[i]) != NULL) {
            score++;
        }
    }
    return score;
}

void input_messages(Message messages[], int *count) {
    printf("Enter up to %d messages (type 'END' to finish):\n", MAX_MESSAGES);
    for (int i = 0; i < MAX_MESSAGES; i++) {
        printf("Message %d: ", i + 1);
        fgets(messages[i].message, MAX_LENGTH, stdin);
        convert_to_lowercase(messages[i].message);
        
        if (strcmp(messages[i].message, "end\n") == 0) {
            break;
        }
        
        messages[i].spam_score = calculate_spam_score(messages[i].message);
        (*count)++;
    }
}

void display_results(const Message messages[], int count) {
    printf("\nSpam Detection Results:\n");
    for (int i = 0; i < count; i++) {
        printf("Message: %s", messages[i].message);
        printf("Spam Score: %d\n", messages[i].spam_score);
        
        if (messages[i].spam_score >= THRESHOLD) {
            printf("Status: SPAM\n\n");
        } else {
            printf("Status: NOT SPAM\n\n");
        }
    }
}

void display_spam_statistics(const Message messages[], int count) {
    int spam_count = 0;
    int non_spam_count = 0;

    for (int i = 0; i < count; i++) {
        if (messages[i].spam_score >= THRESHOLD) {
            spam_count++;
        } else {
            non_spam_count++;
        }
    }
    
    printf("Total Messages: %d\n", count);
    printf("Total SPAM Messages: %d\n", spam_count);
    printf("Total NON-SPAM Messages: %d\n", non_spam_count);
}

int main() {
    Message messages[MAX_MESSAGES];
    int count = 0;

    input_messages(messages, &count);
    display_results(messages, count);
    display_spam_statistics(messages, count);

    return 0;
}