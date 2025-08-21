//GEMINI-pro DATASET v1.0 Category: Text-Based Adventure Game ; Style: multiplayer
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <netdb.h>
#include <sys/socket.h>
#include <netinet/in.h>

#define MAX_PLAYERS 10
#define MAX_NAME_LEN 20
#define MAX_MSG_LEN 1024

typedef struct player {
    int sockfd;
    char name[MAX_NAME_LEN];
    int x, y;
} player_t;

typedef struct room {
    int num_players;
    player_t *players[MAX_PLAYERS];
    char *name;
    char *description;
} room_t;

room_t *rooms[10];
int num_rooms = 0;

int create_room(char *name, char *description) {
    room_t *room = malloc(sizeof(room_t));
    room->num_players = 0;
    room->name = strdup(name);
    room->description = strdup(description);
    rooms[num_rooms++] = room;
    return num_rooms - 1;
}

int join_room(player_t *player, int room_id) {
    if (room_id < 0 || room_id >= num_rooms) {
        return -1;
    }
    room_t *room = rooms[room_id];
    if (room->num_players >= MAX_PLAYERS) {
        return -1;
    }
    room->players[room->num_players++] = player;
    return 0;
}

int leave_room(player_t *player, int room_id) {
    if (room_id < 0 || room_id >= num_rooms) {
        return -1;
    }
    room_t *room = rooms[room_id];
    for (int i = 0; i < room->num_players; i++) {
        if (room->players[i] == player) {
            for (int j = i + 1; j < room->num_players; j++) {
                room->players[j - 1] = room->players[j];
            }
            room->num_players--;
            return 0;
        }
    }
    return -1;
}

int send_message(player_t *player, char *msg) {
    for (int i = 0; i < num_rooms; i++) {
        room_t *room = rooms[i];
        for (int j = 0; j < room->num_players; j++) {
            player_t *p = room->players[j];
            if (p != player) {
                send(p->sockfd, msg, strlen(msg), 0);
            }
        }
    }
    return 0;
}

int main() {
    int sockfd, newsockfd, portno;
    socklen_t clilen;
    char buffer[MAX_MSG_LEN];
    struct sockaddr_in serv_addr, cli_addr;
    int n;

    sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd < 0) {
        perror("ERROR opening socket");
        exit(1);
    }

    bzero((char *) &serv_addr, sizeof(serv_addr));
    portno = 5000;
    serv_addr.sin_family = AF_INET;
    serv_addr.sin_addr.s_addr = INADDR_ANY;
    serv_addr.sin_port = htons(portno);

    if (bind(sockfd, (struct sockaddr *) &serv_addr, sizeof(serv_addr)) < 0) {
        perror("ERROR on binding");
        exit(1);
    }

    listen(sockfd, 5);

    while (1) {
        clilen = sizeof(cli_addr);
        newsockfd = accept(sockfd, (struct sockaddr *) &cli_addr, &clilen);
        if (newsockfd < 0) {
            perror("ERROR on accept");
            exit(1);
        }

        bzero(buffer, MAX_MSG_LEN);
        n = read(newsockfd, buffer, MAX_MSG_LEN - 1);
        if (n < 0) {
            perror("ERROR reading from socket");
            exit(1);
        }

        player_t *player = malloc(sizeof(player_t));
        player->sockfd = newsockfd;
        player->name[0] = '\0';
        player->x = 0;
        player->y = 0;

        send(newsockfd, "Welcome to the game!\n", strlen("Welcome to the game!\n"), 0);
        send(newsockfd, "Please enter your name:\n", strlen("Please enter your name:\n"), 0);

        bzero(buffer, MAX_MSG_LEN);
        n = read(newsockfd, buffer, MAX_MSG_LEN - 1);
        if (n < 0) {
            perror("ERROR reading from socket");
            exit(1);
        }
        strncpy(player->name, buffer, MAX_NAME_LEN - 1);

        create_room("Room 1", "This is room 1.");
        join_room(player, 0);

        send_message(player, "You have joined the game!\n");
        send_message(player, "Current players:\n");
        for (int i = 0; i < num_rooms; i++) {
            room_t *room = rooms[i];
            for (int j = 0; j < room->num_players; j++) {
                player_t *p = room->players[j];
                send_message(player, p->name);
            }
        }

        while (1) {
            bzero(buffer, MAX_MSG_LEN);
            n = read(newsockfd, buffer, MAX_MSG_LEN - 1);
            if (n < 0) {
                perror("ERROR reading from socket");
                exit(1);
            }

            if (strcmp(buffer, "/leave") == 0) {
                leave_room(player, 0);
                send_message(player, "You have left the room.\n");
                break;
            } else {
                send_message(player, buffer);
            }
        }

        close(newsockfd);
    }

    close(sockfd);

    return 0;
}