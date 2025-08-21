//GEMINI-pro DATASET v1.0 Category: System event logger ; Style: multiplayer
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <arpa/inet.h>
#include <netinet/in.h>
#include <netdb.h>
#include <unistd.h>

#define MAX_PLAYERS 10
#define MAX_EVENTS 100
#define MAX_EVENT_SIZE 100

struct event {
    int player_id;
    char event_type;
    char event_data[MAX_EVENT_SIZE];
};

struct player {
    int id;
    int socket;
    char name[MAX_EVENT_SIZE];
};

struct game {
    struct player players[MAX_PLAYERS];
    struct event events[MAX_EVENTS];
    int num_players;
    int num_events;
};

void init_game(struct game *game) {
    game->num_players = 0;
    game->num_events = 0;
}

int add_player(struct game *game, int socket, char *name) {
    if (game->num_players >= MAX_PLAYERS) {
        return -1;
    }

    game->players[game->num_players].id = game->num_players;
    game->players[game->num_players].socket = socket;
    strcpy(game->players[game->num_players].name, name);
    game->num_players++;

    return 0;
}

int remove_player(struct game *game, int player_id) {
    if (player_id < 0 || player_id >= game->num_players) {
        return -1;
    }

    for (int i = player_id; i < game->num_players - 1; i++) {
        game->players[i] = game->players[i + 1];
    }

    game->num_players--;

    return 0;
}

int add_event(struct game *game, struct event *event) {
    if (game->num_events >= MAX_EVENTS) {
        return -1;
    }

    game->events[game->num_events] = *event;
    game->num_events++;

    return 0;
}

int send_event(struct game *game, struct event *event) {
    for (int i = 0; i < game->num_players; i++) {
        if (send(game->players[i].socket, event, sizeof(struct event), 0) < 0) {
            return -1;
        }
    }

    return 0;
}

int main() {
    struct game game;
    init_game(&game);

    int server_socket = socket(AF_INET, SOCK_STREAM, 0);
    if (server_socket < 0) {
        perror("socket");
        return -1;
    }

    struct sockaddr_in server_addr;
    server_addr.sin_family = AF_INET;
    server_addr.sin_addr.s_addr = htonl(INADDR_ANY);
    server_addr.sin_port = htons(5000);

    if (bind(server_socket, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
        perror("bind");
        return -1;
    }

    if (listen(server_socket, MAX_PLAYERS) < 0) {
        perror("listen");
        return -1;
    }

    while (1) {
        fd_set read_fds;
        FD_ZERO(&read_fds);
        FD_SET(server_socket, &read_fds);

        for (int i = 0; i < game.num_players; i++) {
            FD_SET(game.players[i].socket, &read_fds);
        }

        int max_fd = server_socket;
        for (int i = 0; i < game.num_players; i++) {
            if (game.players[i].socket > max_fd) {
                max_fd = game.players[i].socket;
            }
        }

        int num_ready = select(max_fd + 1, &read_fds, NULL, NULL, NULL);
        if (num_ready < 0) {
            perror("select");
            return -1;
        }

        if (FD_ISSET(server_socket, &read_fds)) {
            struct sockaddr_in client_addr;
            socklen_t client_addr_len = sizeof(client_addr);
            int client_socket = accept(server_socket, (struct sockaddr *)&client_addr, &client_addr_len);
            if (client_socket < 0) {
                perror("accept");
                return -1;
            }

            char name[MAX_EVENT_SIZE];
            if (recv(client_socket, name, sizeof(name), 0) < 0) {
                perror("recv");
                return -1;
            }

            if (add_player(&game, client_socket, name) < 0) {
                send(client_socket, "-1", 2, 0);
                close(client_socket);
            } else {
                send(client_socket, "0", 1, 0);
            }
        }

        for (int i = 0; i < game.num_players; i++) {
            if (FD_ISSET(game.players[i].socket, &read_fds)) {
                struct event event;
                if (recv(game.players[i].socket, &event, sizeof(struct event), 0) < 0) {
                    perror("recv");
                    return -1;
                }

                event.player_id = game.players[i].id;
                if (add_event(&game, &event) < 0) {
                    send(game.players[i].socket, "-1", 2, 0);
                } else {
                    send_event(&game, &event);
                }
            }
        }
    }

    return 0;
}