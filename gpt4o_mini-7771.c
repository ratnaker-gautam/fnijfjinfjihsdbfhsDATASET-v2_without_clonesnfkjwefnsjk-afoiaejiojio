//GPT-4o-mini DATASET v1.0 Category: Digital Watermarking ; Style: multiplayer
#include <stdio.h>
#include <string.h>
#include <stdlib.h>

#define MAX_PLAYERS 10
#define MAX_TEXT_LENGTH 256
#define MAX_USERNAME_LENGTH 32

typedef struct {
    char username[MAX_USERNAME_LENGTH];
} Player;

void addWatermark(char *text, const char *username) {
    // Simple watermarking by interspersing username in the text.
    size_t textLength = strlen(text);
    size_t usernameLength = strlen(username);
    
    for (int i = 0; i < usernameLength && i < textLength; i++) {
        if (i % 2 == 0) {
            text[i] = username[i % usernameLength];  // Insert username character
        }
    }
}

void displayWatermarkedText(const char *text) {
    printf("Watermarked Text: %s\n", text);
}

void revealWatermark(const char *text) {
    char revealed[MAX_USERNAME_LENGTH] = {0};
    size_t index = 0;

    for (size_t i = 0; i < strlen(text); i++) {
        if (i % 2 == 0) {
            if (index < MAX_USERNAME_LENGTH - 1) {
                revealed[index++] = text[i];  // Collecting watermark characters
            }
        }
    }
    revealed[index] = '\0';
    printf("Revealed Username: %s\n", revealed);
}

int main() {
    Player players[MAX_PLAYERS];
    int playerCount = 0;
    char text[MAX_TEXT_LENGTH];

    while (playerCount < MAX_PLAYERS) {
        printf("Enter username (or type 'exit' to finish): ");
        fgets(players[playerCount].username, MAX_USERNAME_LENGTH, stdin);
        players[playerCount].username[strcspn(players[playerCount].username, "\n")] = 0; // Remove newline

        if (strcmp(players[playerCount].username, "exit") == 0) {
            break;
        }

        playerCount++;
    }

    printf("Enter the text to be watermarked: ");
    fgets(text, MAX_TEXT_LENGTH, stdin);
    text[strcspn(text, "\n")] = 0; // Remove newline

    for (int i = 0; i < playerCount; i++) {
        addWatermark(text, players[i].username);
        displayWatermarkedText(text);
    }

    printf("Revealing usernames from the watermarked text...\n");
    revealWatermark(text);

    return 0;
}