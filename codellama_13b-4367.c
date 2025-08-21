//Code Llama-13B DATASET v1.0 Category: Chat server ; Style: rigorous
/*
 * Chat Server
 *
 * A simple chat server written in C using the TCP protocol.
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define PORT 8080
#define BUFFER_SIZE 1024
#define MAX_CLIENTS 10

/* Structure to store client information */
struct client_info {
    int sockfd;
    struct sockaddr_in address;
    char buffer[BUFFER_SIZE];
};

int main(void) {
    int server_sockfd, client_sockfd;
    struct sockaddr_in server_address, client_address;
    socklen_t address_len = sizeof(client_address);
    int num_clients = 0;
    struct client_info clients[MAX_CLIENTS];

    /* Create the server socket */
    server_sockfd = socket(AF_INET, SOCK_STREAM, 0);

    /* Setup the server address */
    server_address.sin_family = AF_INET;
    server_address.sin_addr.s_addr = INADDR_ANY;
    server_address.sin_port = htons(PORT);

    /* Bind the socket to the server address */
    bind(server_sockfd, (struct sockaddr *)&server_address, sizeof(server_address));

    /* Listen for incoming connections */
    listen(server_sockfd, MAX_CLIENTS);

    /* Accept incoming connections */
    while (num_clients < MAX_CLIENTS) {
        client_sockfd = accept(server_sockfd, (struct sockaddr *)&client_address, &address_len);
        clients[num_clients].sockfd = client_sockfd;
        clients[num_clients].address = client_address;
        num_clients++;
    }

    /* Receive and broadcast messages from clients */
    while (1) {
        for (int i = 0; i < num_clients; i++) {
            int bytes_received = recv(clients[i].sockfd, clients[i].buffer, BUFFER_SIZE, 0);
            if (bytes_received <= 0) {
                close(clients[i].sockfd);
                clients[i].sockfd = 0;
                continue;
            }
            for (int j = 0; j < num_clients; j++) {
                if (j != i) {
                    send(clients[j].sockfd, clients[i].buffer, bytes_received, 0);
                }
            }
        }
    }

    return 0;
}