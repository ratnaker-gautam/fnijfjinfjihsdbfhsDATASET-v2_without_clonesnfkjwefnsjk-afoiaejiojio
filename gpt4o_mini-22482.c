//GPT-4o-mini DATASET v1.0 Category: Spam Detection System ; Style: cheerful
#include <stdio.h>
#include <string.h>

#define MAX_MESSAGES 100
#define MAX_LENGTH 256
#define SPAM_WORDS 5

void greetUser() {
    printf("🎉 Welcome to the Cheery Spam Detection System! 🎉\n");
    printf("🚀 Let's get started by analyzing your messages for spam!\n");
}

void listSpamWords(char spamWords[][MAX_LENGTH]) {
    printf("⚡ Here are the spam words we'll be looking for:\n");
    for (int i = 0; i < SPAM_WORDS; i++) {
        printf(" - %s\n", spamWords[i]);
    }
}

int checkForSpam(char *message, char spamWords[][MAX_LENGTH]) {
    for (int i = 0; i < SPAM_WORDS; i++) {
        if (strstr(message, spamWords[i]) != NULL) {
            return 1; // Spam detected!
        }
    }
    return 0; // No spam found
}

void analyzeMessages(char messages[][MAX_LENGTH], int count, char spamWords[][MAX_LENGTH]) {
    int spamCount = 0;

    for (int i = 0; i < count; i++) {
        printf("💬 Analyzing message %d: '%s'\n", i + 1, messages[i]);
        if (checkForSpam(messages[i], spamWords)) {
            printf("🚫 Spam detected! Message '%s' contains spam words.\n", messages[i]);
            spamCount++;
        } else {
            printf("✅ No spam in message: '%s'\n", messages[i]);
        }
    }
    printf("🎉 Analysis complete! Total spam messages detected: %d\n", spamCount);
}

int main() {
    greetUser();

    char spamWords[SPAM_WORDS][MAX_LENGTH] = {
        "win a million",
        "free money",
        "click here",
        "urgent",
        "limited time offer"
    };

    listSpamWords(spamWords);

    int messageCount;
    printf("\n🌟 How many messages would you like to analyze? ");
    scanf("%d", &messageCount);
    getchar(); // consume trailing newline

    if (messageCount > MAX_MESSAGES) {
        printf("😱 That's too many messages! We'll only analyze %d messages.\n", MAX_MESSAGES);
        messageCount = MAX_MESSAGES;
    }

    char messages[MAX_MESSAGES][MAX_LENGTH];

    for (int i = 0; i < messageCount; i++) {
        printf("📝 Enter message %d: ", i + 1);
        fgets(messages[i], MAX_LENGTH, stdin);
        messages[i][strcspn(messages[i], "\n")] = '\0'; // removing the newline character
    }

    analyzeMessages(messages, messageCount, spamWords);

    printf("\n🎈 Thank you for using the Cheery Spam Detection System! 🎈\n");
    return 0;
}