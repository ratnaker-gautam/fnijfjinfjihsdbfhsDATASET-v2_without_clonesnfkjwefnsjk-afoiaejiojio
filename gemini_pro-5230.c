//GEMINI-pro DATASET v1.0 Category: Chat server ; Style: ephemeral
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define PORT 6666
#define MAX_CLIENTS 10

struct client {
    int fd;
    struct sockaddr_in addr;
    char name[64];
};

struct chatroom {
    struct client clients[MAX_CLIENTS];
    int num_clients;
};

struct chatroom chatroom;

void send_message(int fd, char *message) {
    int len = strlen(message);
    send(fd, &len, sizeof(int), 0);
    send(fd, message, len, 0);
}

void broadcast_message(char *message) {
    for (int i = 0; i < chatroom.num_clients; i++) {
        send_message(chatroom.clients[i].fd, message);
    }
}

void handle_client(int fd) {
    char buffer[1024];
    int len;

    while ((len = recv(fd, buffer, sizeof(buffer), 0)) > 0) {
        buffer[len] = '\0';
        printf("%s: %s\n", chatroom.clients[fd].name, buffer);
        broadcast_message(buffer);
    }

    close(fd);

    for (int i = 0; i < chatroom.num_clients; i++) {
        if (chatroom.clients[i].fd == fd) {
            chatroom.clients[i] = chatroom.clients[chatroom.num_clients - 1];
            chatroom.num_clients--;
            break;
        }
    }
}

int main() {
    int server_fd, client_fd;
    struct sockaddr_in server_addr, client_addr;
    socklen_t client_addr_len;

    server_fd = socket(AF_INET, SOCK_STREAM, 0);
    if (server_fd == -1) {
        perror("socket");
        exit(1);
    }

    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(PORT);
    server_addr.sin_addr.s_addr = INADDR_ANY;

    if (bind(server_fd, (struct sockaddr *)&server_addr, sizeof(server_addr)) == -1) {
        perror("bind");
        exit(1);
    }

    if (listen(server_fd, 5) == -1) {
        perror("listen");
        exit(1);
    }

    while (1) {
        client_addr_len = sizeof(client_addr);
        client_fd = accept(server_fd, (struct sockaddr *)&client_addr, &client_addr_len);
        if (client_fd == -1) {
            perror("accept");
            exit(1);
        }

        if (chatroom.num_clients >= MAX_CLIENTS) {
            send_message(client_fd, "Sorry, the chatroom is full.");
            close(client_fd);
            continue;
        }

        recv(client_fd, chatroom.clients[chatroom.num_clients].name, sizeof(chatroom.clients[chatroom.num_clients].name), 0);
        chatroom.clients[chatroom.num_clients].fd = client_fd;
        chatroom.clients[chatroom.num_clients].addr = client_addr;
        chatroom.num_clients++;

        send_message(client_fd, "Welcome to the chatroom!");
        broadcast_message(chatroom.clients[chatroom.num_clients - 1].name);

        handle_client(client_fd);
    }

    close(server_fd);

    return 0;
}