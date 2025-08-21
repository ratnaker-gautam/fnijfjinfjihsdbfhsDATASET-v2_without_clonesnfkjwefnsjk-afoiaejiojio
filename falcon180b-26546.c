//Falcon-180B DATASET v1.0 Category: Simple Web Server ; Style: configurable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <errno.h>
#include <unistd.h>
#include <signal.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define MAX_CLIENTS 10
#define PORT 8080
#define BUFFER_SIZE 1024

int client_socket[MAX_CLIENTS];
int client_count = 0;
int master_socket;

void signal_handler(int signum) {
    close(master_socket);
    exit(0);
}

void accept_connection() {
    struct sockaddr_in client_addr;
    socklen_t addr_size = sizeof(client_addr);
    while (1) {
        client_socket[client_count] = accept(master_socket, (struct sockaddr *)&client_addr, &addr_size);
        if (client_socket[client_count] == -1) {
            perror("accept");
            exit(EXIT_FAILURE);
        }
        client_count++;
        if (client_count == MAX_CLIENTS) {
            printf("Maximum clients reached.\n");
            break;
        }
    }
}

void handle_client(int client_socket) {
    char buffer[BUFFER_SIZE];
    while (1) {
        memset(buffer, 0, BUFFER_SIZE);
        int bytes_received = recv(client_socket, buffer, BUFFER_SIZE, 0);
        if (bytes_received <= 0) {
            close(client_socket);
            printf("Client %d disconnected.\n", client_socket);
            break;
        }
        printf("Client %d sent: %s\n", client_socket, buffer);
        send(client_socket, buffer, strlen(buffer), 0);
    }
}

int main() {
    int opt = 1;
    setsockopt(master_socket, SOL_SOCKET, SO_REUSEADDR, &opt, sizeof(opt));

    signal(SIGINT, signal_handler);

    printf("Simple Web Server started on port %d.\n", PORT);
    accept_connection();

    while (1) {
        for (int i = 0; i < client_count; i++) {
            handle_client(client_socket[i]);
        }
    }

    return 0;
}