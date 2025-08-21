//Falcon-180B DATASET v1.0 Category: Natural Language Date Converter ; Style: multiplayer
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <time.h>
#include <stdbool.h>

#define MAX_PLAYERS 10
#define MAX_MESSAGE_LENGTH 100

typedef struct player {
    char name[20];
    int score;
    bool is_admin;
} Player;

typedef struct message {
    char text[MAX_MESSAGE_LENGTH];
    time_t timestamp;
    char sender[20];
} Message;

Player players[MAX_PLAYERS];
Message messages[100];
int num_players = 0;
int num_messages = 0;

void add_player(char* name) {
    strcpy(players[num_players].name, name);
    players[num_players].score = 0;
    players[num_players].is_admin = false;
    num_players++;
}

void send_message(char* text, char* sender) {
    strcpy(messages[num_messages].text, text);
    strcpy(messages[num_messages].sender, sender);
    time_t now = time(NULL);
    messages[num_messages].timestamp = now;
    num_messages++;
}

void print_messages() {
    for (int i = 0; i < num_messages; i++) {
        printf("%s (%s): %s\n", ctime(&messages[i].timestamp), messages[i].sender, messages[i].text);
    }
}

int main() {
    add_player("Alice");
    add_player("Bob");
    add_player("Charlie");

    send_message("Hello world!", "Alice");
    send_message("How are you?", "Bob");

    print_messages();

    return 0;
}