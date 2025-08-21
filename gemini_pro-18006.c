//GEMINI-pro DATASET v1.0 Category: Spam Detection System ; Style: irregular
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <regex.h>

// Regex patterns
#define SPAM_PATTERN "^.*\\b(free|cheap|discount|limited time|win|act now)\\b.*$"
#define NON_SPAM_PATTERN "^.*\\b(news|update|announcement|information|reminder)\\b.*$"

// Function to check if a message is spam
int is_spam(char *message) {
    int spam_match;
    int non_spam_match;

    // Compile the regex patterns
    regex_t spam_regex;
    regex_t non_spam_regex;
    regcomp(&spam_regex, SPAM_PATTERN, REG_ICASE | REG_EXTENDED);
    regcomp(&non_spam_regex, NON_SPAM_PATTERN, REG_ICASE | REG_EXTENDED);

    // Check if the message matches the spam pattern
    spam_match = regexec(&spam_regex, message, 0, NULL, 0);

    // Check if the message matches the non-spam pattern
    non_spam_match = regexec(&non_spam_regex, message, 0, NULL, 0);

    // Free the compiled regex patterns
    regfree(&spam_regex);
    regfree(&non_spam_regex);

    // Return the result
    if (spam_match == 0) {
        return 1;
    } else if (non_spam_match == 0) {
        return 0;
    } else {
        return -1;
    }
}

// Main function
int main() {
    char *messages[] = {
        "Free tickets to Disneyland!",
        "New update for your software",
        "Don't miss out on this limited time offer!",
        "Important announcement from your bank",
        "Win a free cruise!",
        "Reminder: Your bill is due",
        "Cheap flights to Europe",
        "Information about your flight",
        "Act now to get a discount on your next purchase"
    };

    int i;
    for (i = 0; i < 9; i++) {
        if (is_spam(messages[i]) == 1) {
            printf("%s is spam\n", messages[i]);
        } else if (is_spam(messages[i]) == 0) {
            printf("%s is not spam\n", messages[i]);
        } else {
            printf("Could not determine if %s is spam\n", messages[i]);
        }
    }

    return 0;
}