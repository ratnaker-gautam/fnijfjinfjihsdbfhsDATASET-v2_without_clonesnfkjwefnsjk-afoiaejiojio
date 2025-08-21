//GEMINI-pro DATASET v1.0 Category: Spam Detection System ; Style: genius
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Custom hash function to generate a unique signature for each input text
unsigned int hash(const char *str) {
    unsigned int h = 0;
    while (*str != '\0') {
        h += *str++;
    }
    return h;
}

// Data structure to store banned keywords and their corresponding signatures
typedef struct Keyword {
    char *keyword;
    unsigned int signature;
} Keyword;

// Initialize the banned keywords and their signatures
Keyword banned_keywords[] = {
    {"spam", 0xDEADBEEF},
    {"phishing", 0xCAFEBABE},
    {"malware", 0x12345678},
    {"scam", 0x98765432},
    {"virus", 0xABCDEFFF},
    {NULL, 0} // Sentinel to mark the end of the list
};

// Check if the input text contains any banned keywords
int is_spam(const char *text) {
    unsigned int signature = hash(text);

    for (int i = 0; banned_keywords[i].keyword != NULL; i++) {
        if (signature == banned_keywords[i].signature) {
            return 1; // Spam detected
        }
    }

    return 0; // No spam detected
}

// Demonstration of the functionality.
int main() {
    // Sample input texts
    const char *input1 = "This is a legitimate email.";
    const char *input2 = "You've won a free iPhone! Click here to collect your prize.";
    const char *input3 = "Attention! Your account has been compromised. Please click the link to reset your password.";

    // Check for spam
    int result1 = is_spam(input1);
    int result2 = is_spam(input2);
    int result3 = is_spam(input3);

    // Print the results
    printf("Input 1: %s\n", result1 ? "Spam" : "Not spam");
    printf("Input 2: %s\n", result2 ? "Spam" : "Not spam");
    printf("Input 3: %s\n", result3 ? "Spam" : "Not spam");

    return 0;
}