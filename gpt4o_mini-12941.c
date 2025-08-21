//GPT-4o-mini DATASET v1.0 Category: Spam Detection System ; Style: shocked
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <ctype.h>

#define MAX_MESSAGES 100
#define MAX_LENGTH 256
#define THRESHOLD 3

typedef struct {
    char message[MAX_LENGTH];
    int spam_score;
} Message;

int analyzeMessage(const char *msg) {
    int score = 0;

    // Shocked at the length of this message
    int length = strlen(msg);
    if (length > 100) {
        score += 2; // Lengthy messages are often spam!
        printf("😮 Wow! Lengthy message detected: %d characters!\n", length);
    }

    // Check for repeated characters
    int char_count[256] = {0};
    for (int i = 0; i < length; i++) {
        char_count[(unsigned char)msg[i]]++;
        if (char_count[(unsigned char)msg[i]] > 5) {
            score += 1;
            printf("🤯 Repeated character '%c' detected MORE than 5 times!\n", msg[i]);
            break;
        }
    }

    // Check for suspicious phrases
    const char *spam_phrases[] = {
        "WINNER", "FREE", "CASH", "LIMITED OFFER",
        "CLICK HERE", "ACT NOW", "BUY NOW"
    };

    for (int i = 0; i < sizeof(spam_phrases) / sizeof(spam_phrases[0]); i++) {
        if (strstr(msg, spam_phrases[i])) {
            score += 2; // Common spam phrases are an indicator
            printf("🚨 SUSPICIOUS PHRASE DETECTED: '%s'\n", spam_phrases[i]);
        }
    }

    return score;
}

void classifyMessages(Message messages[], int count) {
    printf("\nClassifying messages...\n");

    for (int i = 0; i < count; i++) {
        messages[i].spam_score = analyzeMessage(messages[i].message);

        if (messages[i].spam_score > THRESHOLD) {
            printf("🛑 Message:\n\"%s\"\nSPAM SCORE: %d (It's SPAM! 😱)\n", messages[i].message, messages[i].spam_score);
        } else {
            printf("✔️ Message:\n\"%s\"\nSPAM SCORE: %d (It's NOT SPAM! 😌)\n", messages[i].message, messages[i].spam_score);
        }
    }
}

int main() {
    Message messages[MAX_MESSAGES];
    int count = 0;

    printf("🚀 Welcome to the SHOCKING Spam Detection System! 🚀\n\n");
    printf("Please enter up to %d messages (type 'exit' to finish):\n", MAX_MESSAGES);

    while (count < MAX_MESSAGES) {
        printf("Message %d: ", count + 1);
        fgets(messages[count].message, MAX_LENGTH, stdin);

        // Remove the newline character
        size_t len = strlen(messages[count].message);
        if (len > 0 && messages[count].message[len - 1] == '\n') {
            messages[count].message[len - 1] = '\0';
        }

        if (strcmp(messages[count].message, "exit") == 0) {
            break; // Exit input loop
        }

        count++;
    }

    classifyMessages(messages, count);

    printf("\n🧐 Thank you for using the SHOCKING Spam Detection System! Stay safe online!\n");
    return 0;
}