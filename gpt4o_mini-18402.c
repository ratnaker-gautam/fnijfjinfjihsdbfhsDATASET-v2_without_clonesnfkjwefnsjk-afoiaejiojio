//GPT-4o-mini DATASET v1.0 Category: String manipulation ; Style: funny
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define BUFFER_SIZE 256
#define MAX_STR 100

void scareTheString(char *str) {
    for (int i = 0; i < strlen(str); i++) {
        if (isalpha(str[i])) {
            str[i] = toupper(str[i]);
        } else if (isdigit(str[i])) {
            str[i] += 1; // Scary, increment the digit
            if (str[i] > '9') str[i] = '0'; // Roll over
        }
    }
}

void hideTheString(char *str) {
    for (int i = 0; i < strlen(str); i++) {
        str[i] = '*'; // Replace all with asterisks
    }
}

void loadTheString(char *buffer, int size) {
    printf("Enter a spooky string (max %d characters): ", size - 1);
    fgets(buffer, size, stdin);
    buffer[strcspn(buffer, "\n")] = 0; // Strip newline character
}

int main() {
    char userString[BUFFER_SIZE];
    char treasureHunt[MAX_STR];

    printf("Welcome to the Spooktacular String Manipulator!\n");
    printf("Prepare to unleash the full power of your string!\n");

    loadTheString(userString, BUFFER_SIZE);
    printf("\nYou entered: '%s'\n\n", userString);

    printf("Now, let's scare that string shall we?\n");
    scareTheString(userString);
    printf("Here's the spooky version: '%s'\n\n", userString);

    printf("Now let's hide that string like it's in a haunted house!\n");
    hideTheString(userString);
    printf("Now you see it, now you don't: '%s'\n\n", userString);

    char *revealString = strdup(userString);
    if (revealString == NULL) {
        fprintf(stderr, "Memory allocation failed! (Get out quick! 😱)\n");
        return 1;
    }

    printf("Let's play a game! If you can guess the secret word, you'll find treasure!\n");
    snprintf(treasureHunt, MAX_STR, "ghostly_treasure"); // Our secret word is ghostly_treasure
    
    char guess[MAX_STR];
    printf("Take a wild guess: ");
    fgets(guess, sizeof(guess), stdin);
    guess[strcspn(guess, "\n")] = 0; // Strip newline character

    // Check for guess correctness
    if (strcasecmp(guess, treasureHunt) == 0) {
        printf("🎉 You found it! A bag of marshmallows is yours! 🎉\n");
    } else {
        printf("Boo! Wrong guess! You unleashed a horde of angry squirrels!\n");
    }

    printf("\nNow let's realign our spooky string with the secrets!\n");
    printf("The hidden spooky string was: '%s'\n", revealString);
    free(revealString);  // Good ghost practice is to free the spirits!

    // Did you know? We're even counting the vowels in the spooky string.
    int vowelCount = 0;
    for (int i = 0; i < strlen(userString); i++) {
        char ch = tolower(userString[i]);
        if (ch == 'a' || ch == 'e' || ch == 'i' || ch == 'o' || ch == 'u') {
            vowelCount++;
        }
    }
    printf("Your spooky string has %d vowels. Now that's a real haunted count!\n", vowelCount);

    printf("\nThank you for playing! The ghosts and I hope you had a spooktacular time!\n");
    return 0;
}