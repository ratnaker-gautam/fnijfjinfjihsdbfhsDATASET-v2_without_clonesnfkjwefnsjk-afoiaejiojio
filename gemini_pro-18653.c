//GEMINI-pro DATASET v1.0 Category: Game of Life ; Style: multiplayer
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define PORT 8080
#define MAX_PLAYERS 4
#define GRID_SIZE 20
#define MAX_MSG_SIZE 1024

struct player {
    int id;
    int x;
    int y;
    int alive;
};

struct game {
    struct player players[MAX_PLAYERS];
    int num_players;
    char grid[GRID_SIZE][GRID_SIZE];
};

void init_game(struct game *g) {
    g->num_players = 0;
    for (int i = 0; i < GRID_SIZE; i++) {
        for (int j = 0; j < GRID_SIZE; j++) {
            g->grid[i][j] = 0;
        }
    }
}

void add_player(struct game *g, int id, int x, int y) {
    if (g->num_players < MAX_PLAYERS) {
        g->players[g->num_players].id = id;
        g->players[g->num_players].x = x;
        g->players[g->num_players].y = y;
        g->players[g->num_players].alive = 1;
        g->num_players++;
    }
}

void remove_player(struct game *g, int id) {
    for (int i = 0; i < g->num_players; i++) {
        if (g->players[i].id == id) {
            g->players[i] = g->players[g->num_players - 1];
            g->num_players--;
            break;
        }
    }
}

void update_grid(struct game *g) {
    for (int i = 0; i < GRID_SIZE; i++) {
        for (int j = 0; j < GRID_SIZE; j++) {
            int count = 0;
            for (int k = -1; k <= 1; k++) {
                for (int l = -1; l <= 1; l++) {
                    if (k == 0 && l == 0) {
                        continue;
                    }
                    int x = i + k;
                    int y = j + l;
                    if (x >= 0 && x < GRID_SIZE && y >= 0 && y < GRID_SIZE) {
                        count += g->grid[x][y];
                    }
                }
            }
            if (g->grid[i][j] == 1) {
                if (count < 2 || count > 3) {
                    g->grid[i][j] = 0;
                }
            } else {
                if (count == 3) {
                    g->grid[i][j] = 1;
                }
            }
        }
    }
}

void send_grid(struct game *g) {
    char msg[MAX_MSG_SIZE];
    sprintf(msg, "%d", g->num_players);
    for (int i = 0; i < g->num_players; i++) {
        sprintf(msg + strlen(msg), " %d %d %d", g->players[i].id, g->players[i].x, g->players[i].y);
    }
    for (int i = 0; i < GRID_SIZE; i++) {
        for (int j = 0; j < GRID_SIZE; j++) {
            sprintf(msg + strlen(msg), " %d", g->grid[i][j]);
        }
    }
    for (int i = 0; i < g->num_players; i++) {
        send(g->players[i].id, msg, strlen(msg), 0);
    }
}

int main() {
    int sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd == -1) {
        perror("socket");
        return 1;
    }

    struct sockaddr_in servaddr;
    memset(&servaddr, 0, sizeof(servaddr));
    servaddr.sin_family = AF_INET;
    servaddr.sin_addr.s_addr = INADDR_ANY;
    servaddr.sin_port = htons(PORT);

    if (bind(sockfd, (struct sockaddr *)&servaddr, sizeof(servaddr)) == -1) {
        perror("bind");
        return 1;
    }

    if (listen(sockfd, 5) == -1) {
        perror("listen");
        return 1;
    }

    struct game g;
    init_game(&g);

    while (1) {
        int connfd = accept(sockfd, (struct sockaddr *)NULL, NULL);
        if (connfd == -1) {
            perror("accept");
            continue;
        }

        char buf[MAX_MSG_SIZE];
        int nbytes = recv(connfd, buf, MAX_MSG_SIZE, 0);
        if (nbytes == -1) {
            perror("recv");
            close(connfd);
            continue;
        }

        int id, x, y;
        sscanf(buf, "%d %d %d", &id, &x, &y);
        add_player(&g, connfd, x, y);

        while (1) {
            nbytes = recv(connfd, buf, MAX_MSG_SIZE, 0);
            if (nbytes == -1) {
                perror("recv");
                remove_player(&g, connfd);
                close(connfd);
                break;
            } else if (nbytes == 0) {
                remove_player(&g, connfd);
                close(connfd);
                break;
            }

            int dir;
            sscanf(buf, "%d", &dir);
            switch (dir) {
                case 0: // up
                    g.players[connfd].y--;
                    break;
                case 1: // right
                    g.players[connfd].x++;
                    break;
                case 2: // down
                    g.players[connfd].y++;
                    break;
                case 3: // left
                    g.players[connfd].x--;
                    break;
            }

            update_grid(&g);
            send_grid(&g);
        }
    }

    close(sockfd);
    return 0;
}