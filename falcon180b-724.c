//Falcon-180B DATASET v1.0 Category: Cat Language Translator ; Style: multiplayer
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <time.h>

#define MAX_PLAYERS 10
#define MAX_MESSAGE_LENGTH 100

// Struct to hold player info
typedef struct {
    char name[20];
    int score;
} Player;

// Struct to hold chat message info
typedef struct {
    char sender[20];
    char message[MAX_MESSAGE_LENGTH];
    time_t timestamp;
} Message;

// Global vars
Player players[MAX_PLAYERS];
int num_players;
Message messages[100];
int num_messages;

// Function prototypes
void add_player(char* name);
void send_message(char* message);
void display_messages();

int main() {
    srand(time(NULL));
    num_players = 0;
    num_messages = 0;

    // Add default player
    strcpy(players[0].name, "Player 1");
    players[0].score = 0;
    num_players++;

    // Main game loop
    while (1) {
        printf("Current players:\n");
        for (int i = 0; i < num_players; i++) {
            printf("%s - Score: %d\n", players[i].name, players[i].score);
        }

        char input[MAX_MESSAGE_LENGTH];
        printf("Enter message: ");
        fgets(input, MAX_MESSAGE_LENGTH, stdin);
        send_message(input);

        display_messages();
    }

    return 0;
}

void add_player(char* name) {
    if (num_players >= MAX_PLAYERS) {
        printf("Max players reached!\n");
        return;
    }

    strcpy(players[num_players].name, name);
    players[num_players].score = 0;
    num_players++;
}

void send_message(char* message) {
    if (num_messages >= 100) {
        printf("Max messages reached!\n");
        return;
    }

    Message new_message;
    strcpy(new_message.sender, players[0].name); // Default sender for now
    strcpy(new_message.message, message);
    new_message.timestamp = time(NULL);
    messages[num_messages++] = new_message;
}

void display_messages() {
    printf("\nMessages:\n");
    for (int i = 0; i < num_messages; i++) {
        printf("%s (%ld): %s\n", messages[i].sender, messages[i].timestamp, messages[i].message);
    }
}