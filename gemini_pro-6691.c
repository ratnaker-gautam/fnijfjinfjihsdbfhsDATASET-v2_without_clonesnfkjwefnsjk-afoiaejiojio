//GEMINI-pro DATASET v1.0 Category: Spam Detection System ; Style: excited
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Hey, we're on a roll here! Let's build a spam detector that's so good, it'll make Gmail jealous!

// We'll start with a list of common spammy words and phrases.
// Just imagine, this is like the spam police, ready to take down those pesky spammers!
char *spammyWords[] = {
    "FREE", "MONEY", "GUARANTEED", "URGENT", "ACT NOW",
    "WIN A PRIZE", "100% RISK FREE", "DON'T MISS OUT", "LIMITED TIME OFFER",
    "AMAZING RESULTS", "SECRET FORMULA", "MIRACLE CURE"
};

// And now, let's create a function to check if a message contains any of these spammy words.
// This function is like a spam-sniffing bloodhound!
int isSpam(char *message) {
    // First, let's convert the message to lowercase. That way, we can ignore case when checking for spammy words.
    char *lowerMessage = malloc(strlen(message) + 1);
    strcpy(lowerMessage, message);
    for (int i = 0; i < strlen(lowerMessage); i++) {
        lowerMessage[i] = tolower(lowerMessage[i]);
    }

    // Now, let's loop through the list of spammy words.
    for (int i = 0; i < sizeof(spammyWords) / sizeof(char *); i++) {
        // If we find a spammy word in the message, we're going to pounce on it!
        if (strstr(lowerMessage, spammyWords[i]) != NULL) {
            // We found a spammy word! Quick, release the spam hounds!
            free(lowerMessage);
            return 1;
        }
    }

    // If we didn't find any spammy words, we're going to give the message the green light.
    free(lowerMessage);
    return 0;
}

// Alright, let's test out our spam detector with some messages!
// Just imagine, this is like the spam Olympics, and our detector is the star athlete!
int main() {
    // Here are some messages we'll check:
    char *message1 = "Hey, check out this amazing offer!";
    char *message2 = "Don't miss out on this limited time offer!";
    char *message3 = "Urgent: You've won a prize!";
    char *message4 = "This is a normal message, nothing to see here.";

    // Let's see if our spam detector can catch these spammy messages!
    if (isSpam(message1)) {
        printf("Message 1 is spam!\n");
    } else {
        printf("Message 1 is not spam.\n");
    }

    if (isSpam(message2)) {
        printf("Message 2 is spam!\n");
    } else {
        printf("Message 2 is not spam.\n");
    }

    if (isSpam(message3)) {
        printf("Message 3 is spam!\n");
    } else {
        printf("Message 3 is not spam.\n");
    }

    if (isSpam(message4)) {
        printf("Message 4 is spam!\n");
    } else {
        printf("Message 4 is not spam.\n");
    }

    return 0;
}