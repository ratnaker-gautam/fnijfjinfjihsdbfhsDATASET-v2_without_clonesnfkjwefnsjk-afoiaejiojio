//GPT-4o-mini DATASET v1.0 Category: Spam Detection System ; Style: shape shifting
#include <stdio.h>
#include <string.h>
#include <stdlib.h>

#define MAX_MESSAGES 100
#define MAX_LENGTH 256

// Spam detection keywords
const char *spam_keywords[] = {
    "win", "free", "winner", "money", "cash", "urgent", "best price", 
    "lottery", "risk-free", "guaranteed", "credit", "deal", NULL
};

// Structure to store message information
typedef struct {
    char text[MAX_LENGTH];
    int spam_score;
} Message;

// Function prototypes
void getInputMessages(Message messages[], int *count);
void analyzeMessages(Message messages[], int count);
void displayResults(Message messages[], int count);
int checkSpam(const char *message);

int main() {
    Message messages[MAX_MESSAGES];
    int count = 0;

    printf("Welcome to the Shape-Shifting Spam Detection System!\n");
    getInputMessages(messages, &count);
    analyzeMessages(messages, count);
    displayResults(messages, count);

    return 0;
}

void getInputMessages(Message messages[], int *count) {
    char input[MAX_LENGTH];

    printf("Enter up to %d messages (type 'exit' to finish):\n", MAX_MESSAGES);
    while (*count < MAX_MESSAGES) {
        printf("Message %d: ", *count + 1);
        fgets(input, sizeof(input), stdin);
        input[strcspn(input, "\n")] = 0; // Remove newline character

        if (strcmp(input, "exit") == 0) {
            break;
        }
        
        strncpy(messages[*count].text, input, MAX_LENGTH);
        messages[*count].spam_score = 0; // Initialize spam score
        (*count)++;
    }
}

void analyzeMessages(Message messages[], int count) {
    for (int i = 0; i < count; i++) {
        messages[i].spam_score = checkSpam(messages[i].text);
    }
}

void displayResults(Message messages[], int count) {
    printf("\nSpam Analysis Results:\n");
    for (int i = 0; i < count; i++) {
        printf("Message %d: \"%s\"\n", i + 1, messages[i].text);
        if (messages[i].spam_score > 0) {
            printf(" -> Spam Score: %d (Possible Spam)\n", messages[i].spam_score);
        } else {
            printf(" -> Spam Score: %d (Not Spam)\n", messages[i].spam_score);
        }
    }
}

int checkSpam(const char *message) {
    int score = 0;
    const char **keyword = spam_keywords;

    while (*keyword) {
        if (strstr(message, *keyword)) {
            score++;
        }
        keyword++;
    }
    return score;
}