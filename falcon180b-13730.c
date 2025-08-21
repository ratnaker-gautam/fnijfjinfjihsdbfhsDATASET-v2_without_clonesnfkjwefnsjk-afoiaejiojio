//Falcon-180B DATASET v1.0 Category: Game ; Style: decentralized
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_PLAYERS 10
#define MAX_ROUNDS 10
#define MAX_CHAT_MESSAGE_LENGTH 100

typedef struct {
    char name[20];
    int score;
} Player;

typedef struct {
    Player players[MAX_PLAYERS];
    int num_players;
    int current_round;
    char chat_messages[MAX_ROUNDS][MAX_CHAT_MESSAGE_LENGTH];
    int num_chat_messages;
} Game;

void initialize_game(Game* game) {
    memset(game, 0, sizeof(Game));
}

void add_player(Game* game, const char* name) {
    strncpy(game->players[game->num_players].name, name, sizeof(game->players[game->num_players].name));
    game->players[game->num_players].score = 0;
    game->num_players++;
}

void start_round(Game* game) {
    game->current_round++;
    game->num_chat_messages = 0;
}

void send_message(Game* game, const char* message) {
    if (game->num_chat_messages < MAX_ROUNDS) {
        strncpy(game->chat_messages[game->num_chat_messages], message, sizeof(game->chat_messages[game->num_chat_messages]));
        game->num_chat_messages++;
    }
}

int main() {
    Game game;
    initialize_game(&game);

    add_player(&game, "Alice");
    add_player(&game, "Bob");
    add_player(&game, "Charlie");

    start_round(&game);

    send_message(&game, "Alice: Hello everyone!");
    send_message(&game, "Bob: Hi Alice!");
    send_message(&game, "Charlie: Hey guys!");

    for (int i = 0; i < game.num_chat_messages; i++) {
        printf("%s: %s\n", game.players[i].name, game.chat_messages[i]);
    }

    return 0;
}