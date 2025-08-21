//GEMINI-pro DATASET v1.0 Category: Spam Detection System ; Style: light-weight
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <regex.h>

// Define the maximum length of an email message
#define MAX_MSG_LEN 1024

// Define the regular expression patterns to match spam
// This pattern matches email messages that have the word "Viagra" in the subject or body
char *pattern_1 = "^Subject:.*Viagra.*$|^.*Viagra.*$";
// This pattern matches email messages that have the phrase "Nigerian prince" in the body
char *pattern_2 = ".*Nigerian prince.*";

// Function to check if an email message is spam
int is_spam(char *msg) {
    // Compile the regular expressions
    regex_t regex_1;
    regex_t regex_2;
    int ret = regcomp(&regex_1, pattern_1, REG_ICASE);
    if (ret != 0) {
        fprintf(stderr, "Error compiling regex pattern 1: %s\n", strerror(ret));
        return -1;
    }
    ret = regcomp(&regex_2, pattern_2, REG_ICASE);
    if (ret != 0) {
        fprintf(stderr, "Error compiling regex pattern 2: %s\n", strerror(ret));
        return -1;
    }

    // Match the email message against the regular expressions
    int matches_pattern_1 = regexec(&regex_1, msg, 0, NULL, 0);
    int matches_pattern_2 = regexec(&regex_2, msg, 0, NULL, 0);

    // Free the compiled regular expressions
    regfree(&regex_1);
    regfree(&regex_2);

    // Return true if the email message matches either of the regular expressions
    return (matches_pattern_1 == 0 || matches_pattern_2 == 0);
}

// Main function
int main() {
    // Get the email message from the user
    char msg[MAX_MSG_LEN];
    printf("Enter the email message:\n");
    fgets(msg, MAX_MSG_LEN, stdin);

    // Check if the email message is spam
    int is_spam_result = is_spam(msg);

    // Print the result
    if (is_spam_result == -1) {
        printf("Error checking for spam\n");
    } else if (is_spam_result == 0) {
        printf("The email message is not spam\n");
    } else {
        printf("The email message is spam\n");
    }

    return 0;
}