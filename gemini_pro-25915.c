//GEMINI-pro DATASET v1.0 Category: Queue Implementation ; Style: multiplayer
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_PLAYERS 4
#define MAX_MESSAGES 100

typedef struct {
    char name[20];
    int score;
} player_t;

typedef struct {
    player_t players[MAX_PLAYERS];
    int num_players;
} player_list_t;

typedef struct {
    char message[100];
    int sender;
} message_t;

typedef struct {
    message_t messages[MAX_MESSAGES];
    int head;
    int tail;
} message_queue_t;

player_list_t player_list;
message_queue_t message_queue;

void init_player_list() {
    player_list.num_players = 0;
}

void add_player(char *name) {
    if (player_list.num_players < MAX_PLAYERS) {
        strcpy(player_list.players[player_list.num_players].name, name);
        player_list.players[player_list.num_players].score = 0;
        player_list.num_players++;
    }
}

void init_message_queue() {
    message_queue.head = 0;
    message_queue.tail = 0;
}

void send_message(char *message, int sender) {
    if ((message_queue.tail + 1) % MAX_MESSAGES != message_queue.head) {
        strcpy(message_queue.messages[message_queue.tail].message, message);
        message_queue.messages[message_queue.tail].sender = sender;
        message_queue.tail = (message_queue.tail + 1) % MAX_MESSAGES;
    }
}

void receive_messages(int player) {
    while (message_queue.head != message_queue.tail) {
        printf("%s: %s\n", player_list.players[message_queue.messages[message_queue.head].sender].name, message_queue.messages[message_queue.head].message);
        message_queue.head = (message_queue.head + 1) % MAX_MESSAGES;
    }
}

void print_leaderboard() {
    for (int i = 0; i < player_list.num_players; i++) {
        printf("%s: %d\n", player_list.players[i].name, player_list.players[i].score);
    }
}

int main() {
    init_player_list();
    init_message_queue();

    add_player("Player 1");
    add_player("Player 2");
    add_player("Player 3");
    add_player("Player 4");

    send_message("Hello, everyone!", 0);
    send_message("I'm new here.", 1);
    send_message("Nice to meet you all.", 2);
    send_message("Let's play a game!", 3);

    receive_messages(0);
    receive_messages(1);
    receive_messages(2);
    receive_messages(3);

    print_leaderboard();

    return 0;
}