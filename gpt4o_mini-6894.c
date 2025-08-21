//GPT-4o-mini DATASET v1.0 Category: Spam Detection System ; Style: energetic
#include <stdio.h>
#include <string.h>
#include <stdlib.h>

#define SPAM_KEYWORDS 5
#define MAX_MESSAGE_LENGTH 256

// Declare the array of spam keywords
const char* spam_keywords[SPAM_KEYWORDS] = {
    "offer",
    "free",
    "winner",
    "click here",
    "urgent"
};

// Function to check if the message is spam
int is_spam_message(const char *message) {
    // Loop through each keyword and check if it's in the message
    for (int i = 0; i < SPAM_KEYWORDS; i++) {
        if (strstr(message, spam_keywords[i]) != NULL) {
            return 1; // Found spam keyword
        }
    }
    return 0; // No spam keyword found
}

void animate_message(const char *message) {
    printf("\nAnalyzing your message: \"%s\"\n", message);
    printf("-------------------------------------------------------\n");
    printf("|                Spam Detection in Progress         |\n");
    printf("-------------------------------------------------------\n");
    
    // Simple animation that simulates progress
    for (int i = 0; i < 5; i++) {
        printf(".");
        fflush(stdout);
        usleep(500000); // Sleep for 0.5 seconds
    }
    
    printf("\n-------------------------------------------------------\n");
}

int main() {
    char message[MAX_MESSAGE_LENGTH];

    printf("=======================================================\n");
    printf("            🚀 Spam Detection System 🚀               \n");
    printf("=======================================================\n");
    printf("Enter your message (max %d characters): ", MAX_MESSAGE_LENGTH - 1);
    fgets(message, sizeof(message), stdin); // Read user message

    // Remove newline character if present
    message[strcspn(message, "\n")] = 0;

    animate_message(message); // Perform the animation

    // Check if the message is spam
    if (is_spam_message(message)) {
        printf("🚫 Warning: Your message is detected as SPAM! 🚫\n");
    } else {
        printf("✅ Great! Your message is clean and spam-free! ✅\n");
    }

    printf("=======================================================\n");
    printf("Thanks for using the Spam Detection System! Bye! ✌️\n");
    
    return 0;
}