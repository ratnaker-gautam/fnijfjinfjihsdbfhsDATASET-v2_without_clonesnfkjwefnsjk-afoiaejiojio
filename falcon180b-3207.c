//Falcon-180B DATASET v1.0 Category: Color Code Converter ; Style: multiplayer
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <math.h>

#define MAX_PLAYERS 4
#define MAX_CHAT_MESSAGES 100
#define MAX_CHAT_MESSAGE_LENGTH 100

typedef struct Player {
    char name[16];
    int score;
    int color;
} Player;

typedef struct ChatMessage {
    char text[MAX_CHAT_MESSAGE_LENGTH];
    int playerId;
} ChatMessage;

Player players[MAX_PLAYERS];
ChatMessage chatMessages[MAX_CHAT_MESSAGES];
int numPlayers;
int numChatMessages;

void init() {
    for (int i = 0; i < MAX_PLAYERS; i++) {
        strcpy(players[i].name, "Player ");
        players[i].score = 0;
        players[i].color = rand() % 7;
    }
    numPlayers = 0;
    numChatMessages = 0;
}

void addPlayer(char* name) {
    if (numPlayers >= MAX_PLAYERS) {
        printf("Maximum number of players reached.\n");
        return;
    }
    strcpy(players[numPlayers].name, name);
    numPlayers++;
}

void sendMessage(char* text) {
    if (numChatMessages >= MAX_CHAT_MESSAGES) {
        printf("Maximum number of chat messages reached.\n");
        return;
    }
    ChatMessage message;
    strcpy(message.text, text);
    message.playerId = rand() % numPlayers;
    chatMessages[numChatMessages++] = message;
}

void update() {
    for (int i = 0; i < numPlayers; i++) {
        players[i].score += rand() % 10;
    }
}

void printPlayers() {
    for (int i = 0; i < numPlayers; i++) {
        printf("%s (%d points, color %d)\n", players[i].name, players[i].score, players[i].color);
    }
}

void printChat() {
    for (int i = 0; i < numChatMessages; i++) {
        ChatMessage message = chatMessages[i];
        printf("%s (%d): %s\n", players[message.playerId].name, message.playerId, message.text);
    }
}

int main() {
    init();
    addPlayer("Alice");
    addPlayer("Bob");
    addPlayer("Charlie");
    addPlayer("Dave");
    sendMessage("Hello, everyone!");
    sendMessage("How are you doing today?");
    update();
    printPlayers();
    printChat();
    return 0;
}