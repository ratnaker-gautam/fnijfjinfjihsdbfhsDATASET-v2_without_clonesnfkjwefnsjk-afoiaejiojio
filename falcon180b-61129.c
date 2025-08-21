//Falcon-180B DATASET v1.0 Category: Chat server ; Style: all-encompassing
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <errno.h>
#include <unistd.h>
#include <arpa/inet.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <sys/time.h>

#define BUFFER_SIZE 1024
#define MAX_CLIENTS 10

struct client {
    int sock;
    char name[20];
};

int main(int argc, char **argv) {
    int server_sock, client_sock, addrlen;
    struct sockaddr_in server_addr, client_addr;
    char buffer[BUFFER_SIZE];
    struct client clients[MAX_CLIENTS];
    int num_clients = 0;

    if ((server_sock = socket(AF_INET, SOCK_STREAM, 0)) == -1) {
        perror("socket");
        exit(1);
    }

    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(5000);
    server_addr.sin_addr.s_addr = htonl(INADDR_ANY);

    if (bind(server_sock, (struct sockaddr *)&server_addr, sizeof(server_addr)) == -1) {
        perror("bind");
        exit(1);
    }

    if (listen(server_sock, 5) == -1) {
        perror("listen");
        exit(1);
    }

    printf("Chat server started on port 5000\n");

    while (1) {
        memset(buffer, 0, BUFFER_SIZE);
        addrlen = sizeof(client_addr);

        if ((client_sock = accept(server_sock, (struct sockaddr *)&client_addr, &addrlen)) == -1) {
            perror("accept");
            exit(1);
        }

        printf("Client connected with IP %s and port %d\n", inet_ntoa(client_addr.sin_addr), ntohs(client_addr.sin_port));

        for (int i = 0; i < num_clients; i++) {
            if (clients[i].sock == -1) {
                clients[i].sock = client_sock;
                strcpy(clients[i].name, "Client");
                num_clients++;
                break;
            }
        }

        if (num_clients == MAX_CLIENTS) {
            send(client_sock, "Server is full\n", strlen("Server is full\n"), 0);
            close(client_sock);
            continue;
        }

        send(client_sock, "Welcome to the chat server\n", strlen("Welcome to the chat server\n"), 0);
        send(client_sock, "Please enter your name: ", strlen("Please enter your name: "), 0);
    }

    return 0;
}