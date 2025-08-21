//GPT-4o-mini DATASET v1.0 Category: Spam Detection System ; Style: Romeo and Juliet
#include <stdio.h>
#include <string.h>
#include <stdbool.h>

#define MAX_MESSAGES 100
#define MAX_LENGTH 256

typedef struct {
    char message[MAX_LENGTH];
    int spam_count;
} Message;

void display_intro() {
    printf("In fair Verona, where we lay our scene...\n");
    printf("A spam detection system, to gauge the hearts of men!\n\n");
    printf("Here comes the spam, a most vile villain,\n");
    printf("In every line, it doth spread its poison.\n\n");
}

bool is_spam(const char *msg) {
    const char *spam_keywords[] = {"win", "free", "click here", "earn money", "urgent", "money", NULL};
    for (int i = 0; spam_keywords[i] != NULL; i++) {
        if (strstr(msg, spam_keywords[i]) != NULL) {
            return true;
        }
    }
    return false;
}

void detect_spam_messages(Message messages[], int count) {
    for (int i = 0; i < count; i++) {
        if (is_spam(messages[i].message)) {
            messages[i].spam_count++;
            printf("Alas! ‘Tis spam detected! Message %d: '%s' - Counted as spam.\n", i + 1, messages[i].message);
        }
        else {
            printf("Affirmative! Message %d: '%s' - Pure of heart.\n", i + 1, messages[i].message);
        }
    }
}

void display_summary(const Message messages[], int count) {
    printf("\nA tale of %d messages:\n", count);
    for (int i = 0; i < count; i++) {
        printf("Message %d: '%s' - Spam count: %d\n", i + 1, messages[i].message, messages[i].spam_count);
    }
}

int main() {
    display_intro();

    Message messages[MAX_MESSAGES] = {
        {"Win a free vacation now!", 0},
        {"Hello, how art thou?", 0},
        {"Click here to earn money fast!", 0},
        {"A fair rose by any name would smell as sweet.", 0},
        {"Urgent: Your account has been compromised!", 0},
        {"To be, or not to be, that is the question.", 0},
        {"Congratulations! You have won a lottery!", 0},
        {"Parting is such sweet sorrow.", 0},
        {"Limited time offer: Free gift cards!", 0},
        {"Henceforth, I vow to love but thee.", 0},
    };

    int message_count = 10;

    detect_spam_messages(messages, message_count);
    display_summary(messages, message_count);

    return 0;
}