//GEMINI-pro DATASET v1.0 Category: File system simulation ; Style: multiplayer
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <netdb.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <unistd.h>
#include <fcntl.h>

#define MAX_CLIENTS 10
#define MAX_FILES 100
#define MAX_FILE_SIZE 1024

struct client {
    int sockfd;
    char username[32];
    char current_dir[1024];
    int files[MAX_FILES];
};

struct file {
    char name[32];
    char data[MAX_FILE_SIZE];
    int size;
};

struct server {
    int sockfd;
    struct client clients[MAX_CLIENTS];
    struct file files[MAX_FILES];
};

void send_message(int sockfd, char *message) {
    int len = strlen(message);
    send(sockfd, &len, sizeof(int), 0);
    send(sockfd, message, len, 0);
}

void receive_message(int sockfd, char *message) {
    int len;
    recv(sockfd, &len, sizeof(int), 0);
    recv(sockfd, message, len, 0);
}

void handle_client(struct server *server, int sockfd) {
    char message[1024];
    while (1) {
        receive_message(sockfd, message);
        if (strcmp(message, "quit") == 0) {
            break;
        } else if (strcmp(message, "ls") == 0) {
            char files[1024];
            for (int i = 0; i < MAX_FILES; i++) {
                if (server->files[i].size > 0) {
                    strcat(files, server->files[i].name);
                    strcat(files, "\n");
                }
            }
            send_message(sockfd, files);
        } else if (strcmp(message, "cd") == 0) {
            receive_message(sockfd, message);
            strcpy(server->clients[sockfd].current_dir, message);
        } else if (strcmp(message, "get") == 0) {
            receive_message(sockfd, message);
            for (int i = 0; i < MAX_FILES; i++) {
                if (strcmp(server->files[i].name, message) == 0) {
                    send_message(sockfd, server->files[i].data);
                    break;
                }
            }
        } else if (strcmp(message, "put") == 0) {
            receive_message(sockfd, message);
            int size;
            recv(sockfd, &size, sizeof(int), 0);
            char data[size];
            recv(sockfd, data, size, 0);
            for (int i = 0; i < MAX_FILES; i++) {
                if (server->files[i].size == 0) {
                    strcpy(server->files[i].name, message);
                    strcpy(server->files[i].data, data);
                    server->files[i].size = size;
                    break;
                }
            }
        }
    }
    close(sockfd);
}

int main() {
    struct server server;
    server.sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (server.sockfd == -1) {
        perror("socket");
        return 1;
    }
    struct sockaddr_in addr;
    addr.sin_family = AF_INET;
    addr.sin_port = htons(5000);
    addr.sin_addr.s_addr = INADDR_ANY;
    if (bind(server.sockfd, (struct sockaddr *)&addr, sizeof(addr)) == -1) {
        perror("bind");
        return 1;
    }
    if (listen(server.sockfd, MAX_CLIENTS) == -1) {
        perror("listen");
        return 1;
    }
    while (1) {
        int newsockfd = accept(server.sockfd, NULL, NULL);
        if (newsockfd == -1) {
            perror("accept");
            return 1;
        }
        for (int i = 0; i < MAX_CLIENTS; i++) {
            if (server.clients[i].sockfd == 0) {
                server.clients[i].sockfd = newsockfd;
                strcpy(server.clients[i].username, "Guest");
                strcpy(server.clients[i].current_dir, "/");
                for (int j = 0; j < MAX_FILES; j++) {
                    server.clients[i].files[j] = 0;
                }
                break;
            }
        }
        handle_client(&server, newsockfd);
    }
    close(server.sockfd);
    return 0;
}