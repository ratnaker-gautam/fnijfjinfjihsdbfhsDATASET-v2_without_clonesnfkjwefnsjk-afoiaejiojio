//Falcon-180B DATASET v1.0 Category: Palindrome Checker ; Style: multiplayer
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <stdbool.h>

#define MAX_PLAYERS 10
#define MAX_NAME_LENGTH 20
#define MAX_MESSAGE_LENGTH 100

typedef struct {
    char name[MAX_NAME_LENGTH];
    int score;
} Player;

Player players[MAX_PLAYERS];
int numPlayers;

void initPlayers() {
    for (int i = 0; i < MAX_PLAYERS; i++) {
        strcpy(players[i].name, "");
        players[i].score = 0;
    }
    numPlayers = 0;
}

bool addPlayer(char* name) {
    if (numPlayers >= MAX_PLAYERS) {
        printf("Error: Maximum number of players reached.\n");
        return false;
    }
    strcpy(players[numPlayers].name, name);
    players[numPlayers].score = 0;
    numPlayers++;
    return true;
}

void printPlayers() {
    printf("Players:\n");
    for (int i = 0; i < numPlayers; i++) {
        printf("%s\n", players[i].name);
    }
}

void sendMessage(char* message) {
    for (int i = 0; i < numPlayers; i++) {
        printf("To %s: %s\n", players[i].name, message);
    }
}

char* getMessage(int playerId) {
    char message[MAX_MESSAGE_LENGTH];
    printf("Player %d, enter your message: ", playerId);
    fgets(message, MAX_MESSAGE_LENGTH, stdin);
    return strdup(message);
}

bool isPalindrome(char* message) {
    int length = strlen(message);
    for (int i = 0; i < length / 2; i++) {
        if (tolower(message[i])!= tolower(message[length - i - 1])) {
            return false;
        }
    }
    return true;
}

void gameLoop() {
    char message[MAX_MESSAGE_LENGTH];
    while (true) {
        printf("Enter your message: ");
        fgets(message, MAX_MESSAGE_LENGTH, stdin);
        sendMessage(message);
        if (isPalindrome(message)) {
            printf("Congratulations, %s! You earned 10 points.\n", players[0].name);
            players[0].score += 10;
        } else {
            printf("Sorry, %s. Your message is not a palindrome.\n", players[0].name);
        }
    }
}

int main() {
    initPlayers();
    addPlayer("Player 1");
    gameLoop();
    return 0;
}