//GEMINI-pro DATASET v1.0 Category: Electronic Voting System ; Style: multiplayer
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <pthread.h>
#include <arpa/inet.h>
#include <sys/socket.h>

#define PORT 8080
#define MAX_PLAYERS 10
#define MAX_VOTES 10

typedef struct player {
    char name[20];
    int votes;
    int voted;
} player_t;

typedef struct vote {
    char name[20];
    int votes;
} vote_t;

pthread_mutex_t mutex = PTHREAD_MUTEX_INITIALIZER;
player_t players[MAX_PLAYERS];
vote_t votes[MAX_VOTES];

void* handle_client(void* arg) {
    int client_fd = (int)arg;
    int n;
    char buffer[256];

    while (1) {
        bzero(buffer, sizeof(buffer));
        n = read(client_fd, buffer, sizeof(buffer));
        if (n == 0) {
            printf("Client disconnected\n");
            close(client_fd);
            pthread_exit(NULL);
        }

        if (strncmp(buffer, "JOIN", 4) == 0) {
            char name[20];
            sscanf(buffer, "JOIN %s", name);
            if (strlen(name) > 0) {
                pthread_mutex_lock(&mutex);
                for (int i = 0; i < MAX_PLAYERS; i++) {
                    if (strcmp(players[i].name, name) == 0) {
                        write(client_fd, "ERROR: Name already taken\n", strlen("ERROR: Name already taken\n"));
                        pthread_mutex_unlock(&mutex);
                        continue;
                    }
                }
                for (int i = 0; i < MAX_PLAYERS; i++) {
                    if (strlen(players[i].name) == 0) {
                        strcpy(players[i].name, name);
                        write(client_fd, "OK: Joined game\n", strlen("OK: Joined game\n"));
                        pthread_mutex_unlock(&mutex);
                        break;
                    }
                }
            }
        } else if (strncmp(buffer, "LEAVE", 5) == 0) {
            pthread_mutex_lock(&mutex);
            for (int i = 0; i < MAX_PLAYERS; i++) {
                if (strcmp(players[i].name, buffer + 6) == 0) {
                    memset(players[i].name, 0, sizeof(players[i].name));
                    write(client_fd, "OK: Left game\n", strlen("OK: Left game\n"));
                    pthread_mutex_unlock(&mutex);
                    break;
                }
            }
        } else if (strncmp(buffer, "VOTE", 4) == 0) {
            char name[20];
            sscanf(buffer, "VOTE %s", name);
            if (strlen(name) > 0) {
                pthread_mutex_lock(&mutex);
                for (int i = 0; i < MAX_VOTES; i++) {
                    if (strcmp(votes[i].name, name) == 0) {
                        votes[i].votes++;
                        pthread_mutex_unlock(&mutex);
                        break;
                    }
                }
                for (int i = 0; i < MAX_VOTES; i++) {
                    if (strlen(votes[i].name) == 0) {
                        strcpy(votes[i].name, name);
                        votes[i].votes = 1;
                        pthread_mutex_unlock(&mutex);
                        break;
                    }
                }
            }
        } else if (strncmp(buffer, "RESULT", 6) == 0) {
            pthread_mutex_lock(&mutex);
            int max_votes = 0;
            char winner[20];
            for (int i = 0; i < MAX_VOTES; i++) {
                if (votes[i].votes > max_votes) {
                    max_votes = votes[i].votes;
                    strcpy(winner, votes[i].name);
                }
            }
            write(client_fd, "RESULT: ", strlen("RESULT: "));
            write(client_fd, winner, strlen(winner));
            write(client_fd, "\n", 1);
            pthread_mutex_unlock(&mutex);
        }
    }
}

int main() {
    int server_fd, client_fd;
    struct sockaddr_in address;
    int addrlen = sizeof(address);
    pthread_t tid;

    server_fd = socket(AF_INET, SOCK_STREAM, 0);
    if (server_fd == -1) {
        perror("socket");
        return -1;
    }

    address.sin_family = AF_INET;
    address.sin_addr.s_addr = INADDR_ANY;
    address.sin_port = htons(PORT);

    if (bind(server_fd, (struct sockaddr*)&address, addrlen) == -1) {
        perror("bind");
        return -1;
    }

    if (listen(server_fd, 5) == -1) {
        perror("listen");
        return -1;
    }

    while (1) {
        client_fd = accept(server_fd, (struct sockaddr*)&address, &addrlen);
        if (client_fd == -1) {
            perror("accept");
        } else {
            pthread_create(&tid, NULL, handle_client, (void*)client_fd);
        }
    }

    close(server_fd);
    return 0;
}