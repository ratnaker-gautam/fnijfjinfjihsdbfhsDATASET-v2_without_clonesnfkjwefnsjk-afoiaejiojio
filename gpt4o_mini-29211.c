//GPT-4o-mini DATASET v1.0 Category: Spam Detection System ; Style: detailed
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <ctype.h>

#define MAX_MESSAGES 100
#define MESSAGE_LENGTH 256

typedef struct {
    char messages[MAX_MESSAGES][MESSAGE_LENGTH];
    int count;
} SpamChecker;

void initSpamChecker(SpamChecker *checker) {
    checker->count = 0;
}

void addMessage(SpamChecker *checker, const char *message) {
    if (checker->count < MAX_MESSAGES) {
        strncpy(checker->messages[checker->count], message, MESSAGE_LENGTH);
        checker->messages[checker->count][MESSAGE_LENGTH - 1] = '\0'; // Ensure null termination
        checker->count++;
    } else {
        printf("Message storage is full!\n");
    }
}

int isSpam(const char *message) {
    const char *spamWords[] = {
        "discount", "win", "free", "winner", "money", "click here", "urgent", "prize"
    };
    size_t spamWordsCount = sizeof(spamWords) / sizeof(spamWords[0]);

    for (size_t i = 0; i < spamWordsCount; i++) {
        if (strstr(message, spamWords[i]) != NULL) {
            return 1; // Message is spam
        }
    }
    return 0; // Message is not spam
}

void analyzeMessages(SpamChecker *checker) {
    printf("Analyzing messages...\n");
    for (int i = 0; i < checker->count; i++) {
        if (isSpam(checker->messages[i])) {
            printf("Spam Detected: %s\n", checker->messages[i]);
        } else {
            printf("Not Spam: %s\n", checker->messages[i]);
        }
    }
}

void loadMessagesFromFile(SpamChecker *checker, const char *filename) {
    FILE *file = fopen(filename, "r");
    if (!file) {
        perror("Error opening file");
        return;
    }

    char buffer[MESSAGE_LENGTH];
    while (fgets(buffer, MESSAGE_LENGTH, file) != NULL) {
        buffer[strcspn(buffer, "\n")] = 0; // Remove the newline character
        addMessage(checker, buffer);
    }

    fclose(file);
}

void displayMenu() {
    printf("\nSpam Detection System\n");
    printf("1. Load Messages from File\n");
    printf("2. Analyze Messages\n");
    printf("3. Display All Messages\n");
    printf("4. Exit\n");
    printf("Choose an option: ");
}

void displayMessages(SpamChecker *checker) {
    printf("\nStored Messages:\n");
    for (int i = 0; i < checker->count; i++) {
        printf("%d: %s\n", i + 1, checker->messages[i]);
    }
}

int main() {
    SpamChecker checker;
    initSpamChecker(&checker);

    int choice;
    char filename[100];

    while (1) {
        displayMenu();
        scanf("%d", &choice);
        getchar(); // Consume newline character

        switch (choice) {
            case 1:
                printf("Enter filename: ");
                fgets(filename, sizeof(filename), stdin);
                filename[strcspn(filename, "\n")] = 0; // Remove the newline character
                loadMessagesFromFile(&checker, filename);
                break;
            case 2:
                analyzeMessages(&checker);
                break;
            case 3:
                displayMessages(&checker);
                break;
            case 4:
                printf("Exiting the system.\n");
                exit(0);
            default:
                printf("Invalid choice. Please try again.\n");
        }
    }

    return 0;
}