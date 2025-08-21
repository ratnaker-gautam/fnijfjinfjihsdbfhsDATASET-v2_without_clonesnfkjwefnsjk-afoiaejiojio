//GPT-4o-mini DATASET v1.0 Category: Spam Detection System ; Style: romantic
#include <stdio.h>
#include <string.h>
#include <stdbool.h>

#define MAX_MESSAGE_LENGTH 280
#define SPAM_THRESHOLD 5

// Function Prototype
bool isSpam(char message[], char *spamWords[], int spamWordCount);

// The LoveLetter structure, dedicated to our beloved messages
typedef struct {
    char content[MAX_MESSAGE_LENGTH];
    int loveScore; // measures the beauty of the message
} LoveLetter;

// A function to calculate the affection represented in the message
int calculateLoveScore(char *message) {
    int score = 0;
    // For simplicity, we will award points for certain romantic words
    char *loveWords[] = {"love", "darling", "kiss", "forever", "sweetheart"};
    int loveWordsCount = sizeof(loveWords) / sizeof(loveWords[0]);
    
    for (int i = 0; i < loveWordsCount; ++i) {
        if (strstr(message, loveWords[i]) != NULL) {
            score += 1; // Each romantic word adds a point to our affection
        }
    }
    return score;
}

// The heart of the program, where spam emerges from the shadows
bool isSpam(char message[], char *spamWords[], int spamWordCount) {
    int spamCount = 0;
    
    for (int i = 0; i < spamWordCount; ++i) {
        if (strstr(message, spamWords[i]) != NULL) {
            spamCount++;
        }
    }
    
    return spamCount >= SPAM_THRESHOLD; // If spam words exceed the threshold, it’s a spam
}

// Main program function
int main() {
    // Array of possible spam words, the notorious intruders in our message world
    char *spamWords[] = {"buy", "free", "click", "offer", "winner", "winning", "money", "discount"};
    int spamWordCount = sizeof(spamWords) / sizeof(spamWords[0]);

    LoveLetter myLetter;
    
    // Start with a romantic introduction for our LoveLetter
    printf("Welcome to the LoveLetter Spam Detector.\n");
    printf("Whisper your heart's secrets, and it shall be evaluated...\n");

    // Input the love letter
    printf("Please enter your romantic message (max 280 characters): ");
    fgets(myLetter.content, sizeof(myLetter.content), stdin);
    
    // Remove newline character from the input, if it exists
    myLetter.content[strcspn(myLetter.content, "\n")] = 0;

    // Calculate loveScore
    myLetter.loveScore = calculateLoveScore(myLetter.content);
    
    // Check for spam
    if (isSpam(myLetter.content, spamWords, spamWordCount)) {
        printf("\nOh no! Your message seems to be a little too commercial for love...\n");
        printf("It has been detected as a spam with %d romantic words! 💔\n", myLetter.loveScore);
    } else {
        printf("\nAh! A poetic love note! 💖\n");
        printf("You've filled it with %d romantic words, what a delight!\n", myLetter.loveScore);
        printf("Your heartfelt sentiment will surely touch the soul of the recipient!\n");
    }

    // A playful ending
    printf("Thank you for sharing your feelings. May love always conquer spam!\n");
    return 0;
}