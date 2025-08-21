//MISTRAL-7B DATASET v1.0 Category: Spam Detection System ; Style: romantic
#include <stdio.h>
#include <string.h>
#include <stdbool.h>

#define MAX_EMAIL_SIZE 256
#define NUM_ROMANTIC_WORDS 10

bool is_romantic(char* email, char romantic_words[NUM_ROMANTIC_WORDS][MAX_EMAIL_SIZE]) {
    int count = 0;
    bool is_spam = false;

    for (int i = 0; i < NUM_ROMANTIC_WORDS; i++) {
        size_t len = strlen(romantic_words[i]);

        for (int j = 0; j < strlen(email) - len + 1; j++) {
            if (strncmp(&email[j], romantic_words[i], len) == 0) {
                count++;
                if (count > 3) {
                    is_spam = true;
                    break;
                }
            }
        }

        if (is_spam) {
            break;
        }
    }

    return !is_spam;
}

int main() {
    char romantic_words[NUM_ROMANTIC_WORDS][MAX_EMAIL_SIZE] = {
        "love", "heart", "passion", "romance", "kiss", "hug", "forever", "cherish", "together", "soulmate"
    };

    char email[MAX_EMAIL_SIZE];
    printf("Enter your email: ");
    fgets(email, sizeof(email), stdin);
    email[strcspn(email, "\n")] = '\0';

    bool is_valid_email = true;
    bool is_spam = is_romantic(email, romantic_words);

    if (is_valid_email && is_spam) {
        printf("Your email is a spam.\n");
    } else {
        printf("Your email is valid.\n");
    }

    return 0;
}