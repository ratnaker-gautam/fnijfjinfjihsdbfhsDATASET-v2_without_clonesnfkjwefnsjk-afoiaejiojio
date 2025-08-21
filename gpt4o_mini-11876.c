//GPT-4o-mini DATASET v1.0 Category: Spam Detection System ; Style: post-apocalyptic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>

#define MAX_MESSAGES 100
#define MAX_LENGTH 256

typedef struct {
    char message[MAX_LENGTH];
    int spam_score;
} Message;

void initialize_messages(Message messages[], int count) {
    for (int i = 0; i < count; i++) {
        strcpy(messages[i].message, "");
        messages[i].spam_score = 0;
    }
}

void analyze_message(Message* msg) {
    // Simple analysis: Count occurrences of "win", "free", "click here", "limited time"
    const char* spam_words[] = {"win", "free", "click here", "limited time"};
    int spam_weight[] = {3, 2, 4, 2}; // Each word has a weight
    const int num_words = sizeof(spam_words) / sizeof(spam_words[0]);
    
    for (int i = 0; i < num_words; i++) {
        if (strstr(msg->message, spam_words[i]) != NULL) {
            msg->spam_score += spam_weight[i];
        }
    }

    // Adding extra points for caps
    for (char* p = msg->message; *p != '\0'; p++) {
        if (isupper(*p)) {
            msg->spam_score++;
        }
    }

    // Adding points for length
    if (strlen(msg->message) > 100) {
        msg->spam_score += 2; // Lengthy messages often spammy
    }
}

void evaluate_messages(Message messages[], int count) {
    for (int i = 0; i < count; i++) {
        analyze_message(&messages[i]);
        if (messages[i].spam_score > 5) {
            printf("WARNING: Message detected as SPAM!\nMessage: %s\nSpam Score: %d\n", messages[i].message, messages[i].spam_score);
        } else {
            printf("Message is clean.\nMessage: %s\nSpam Score: %d\n", messages[i].message, messages[i].spam_score);
        }
    }
}

void get_input_messages(Message messages[], int count) {
    printf("Enter messages (end with 'DONE'):\n");
    for (int i = 0; i < count; i++) {
        fgets(messages[i].message, MAX_LENGTH, stdin);
        // Remove newline character
        messages[i].message[strcspn(messages[i].message, "\n")] = 0;
       
        if (strcmp(messages[i].message, "DONE") == 0) {
            break;
        }
    }
}

int main() {
    printf("Welcome to the Post-Apocalyptic Spam Detection System!\n");
    printf("In this world, every word counts... especially the spam words!\n");

    Message messages[MAX_MESSAGES];
    initialize_messages(messages, MAX_MESSAGES);
    
    get_input_messages(messages, MAX_MESSAGES);
    evaluate_messages(messages, MAX_MESSAGES);

    printf("Survival against spam is essential. Fight wisely!\n");
    return 0;
}