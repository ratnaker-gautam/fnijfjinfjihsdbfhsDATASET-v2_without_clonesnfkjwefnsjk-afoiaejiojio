//Falcon-180B DATASET v1.0 Category: Chat server ; Style: invasive
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <time.h>
#include <arpa/inet.h>
#include <sys/socket.h>
#include <sys/types.h>
#include <unistd.h>
#include <errno.h>

#define TRUE 1
#define FALSE 0
#define MAX_CLIENTS 10
#define BUFFER_SIZE 1024

typedef struct client {
    int sock;
    char name[20];
} client_t;

client_t clients[MAX_CLIENTS];
int num_clients = 0;
int main_sock;

void broadcast(int sender_sock, char *msg) {
    for (int i = 0; i < num_clients; i++) {
        if (clients[i].sock!= sender_sock) {
            send(clients[i].sock, msg, strlen(msg), 0);
        }
    }
}

void handle_client(int client_sock) {
    char buffer[BUFFER_SIZE];
    while (TRUE) {
        memset(buffer, 0, BUFFER_SIZE);
        int bytes_received = recv(client_sock, buffer, BUFFER_SIZE, 0);
        if (bytes_received <= 0) {
            close(client_sock);
            broadcast(client_sock, "Client disconnected\n");
            return;
        }

        char *msg = buffer;
        while (*msg!= '\n') {
            msg++;
        }
        *msg = '\0';

        broadcast(client_sock, buffer);
    }
}

int main() {
    int server_sock = socket(AF_INET, SOCK_STREAM, 0);
    if (server_sock == -1) {
        perror("socket");
        exit(EXIT_FAILURE);
    }

    struct sockaddr_in server_addr;
    memset(&server_addr, 0, sizeof(server_addr));
    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(8080);
    inet_pton(AF_INET, "0.0.0.0", &server_addr.sin_addr);

    if (bind(server_sock, (struct sockaddr *)&server_addr, sizeof(server_addr)) == -1) {
        perror("bind");
        exit(EXIT_FAILURE);
    }

    if (listen(server_sock, MAX_CLIENTS) == -1) {
        perror("listen");
        exit(EXIT_FAILURE);
    }

    printf("Chat server started on port 8080\n");

    while (TRUE) {
        socklen_t addr_size = sizeof(struct sockaddr_in);
        int client_sock = accept(server_sock, (struct sockaddr *)&server_addr, &addr_size);
        if (client_sock == -1) {
            perror("accept");
            continue;
        }

        printf("Client connected\n");
        broadcast(client_sock, "Client connected\n");

        memset(&clients[num_clients], 0, sizeof(client_t));
        strncpy(clients[num_clients].name, "Client", 20);
        clients[num_clients].sock = client_sock;
        num_clients++;

        pthread_t thread_id;
        pthread_create(&thread_id, NULL, (void *)handle_client, (void *)&client_sock);
    }

    return 0;
}