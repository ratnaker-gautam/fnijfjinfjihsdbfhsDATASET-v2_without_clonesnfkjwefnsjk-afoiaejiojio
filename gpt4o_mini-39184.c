//GPT-4o-mini DATASET v1.0 Category: Spam Detection System ; Style: Romeo and Juliet
#include <stdio.h>
#include <string.h>

#define MAX_MESSAGES 100
#define MAX_LENGTH 256

typedef struct {
    char content[MAX_LENGTH];
} Message;

typedef struct {
    Message messages[MAX_MESSAGES];
    int count;
} MessageQueue;

void initQueue(MessageQueue *q) {
    q->count = 0;
}

void addMessage(MessageQueue *q, const char *msg) {
    if (q->count < MAX_MESSAGES) {
        strncpy(q->messages[q->count].content, msg, MAX_LENGTH);
        q->messages[q->count].content[MAX_LENGTH - 1] = '\0'; // Ensure null-terminated
        q->count++;
    }
}

int isSpam(const char *msg) {
    // A tragic love story of spam detection
    const char *spamWords[] = {
        "win a free",
        "click here",
        "act now",
        "urgent",
        "money back guarantee",
        "limited time offer"
    };

    for (int i = 0; i < 6; i++) {
        if (strstr(msg, spamWords[i]) != NULL) {
            return 1;  // ‘tis spam, thou hast been detected!
        }
    }
    return 0; // A true love, not spam!
}

void processMessages(MessageQueue *q) {
    for (int i = 0; i < q->count; i++) {
        printf("Processing message: %s\n", q->messages[i].content);
        if (isSpam(q->messages[i].content)) {
            printf("Alas! Spam detected: %s\n", q->messages[i].content);
        } else {
            printf("This message carries love, not spam: %s\n", q->messages[i].content);
        }
    }
}

int main() {
    MessageQueue queue;
    initQueue(&queue);

    addMessage(&queue, "Meet me at the balcony, my love.");
    addMessage(&queue, "Click here to win a free iPhone!");
    addMessage(&queue, "Thou art the sun in my sky.");
    addMessage(&queue, "Urgent! Your account is at risk.");
    addMessage(&queue, "Forsooth, our love shall never die.");

    printf("Welcome to the Spam Detection Chronicles!\n");
    processMessages(&queue);

    return 0;
}