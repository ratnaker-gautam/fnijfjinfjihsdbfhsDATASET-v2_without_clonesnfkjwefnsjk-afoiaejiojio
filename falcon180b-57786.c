//Falcon-180B DATASET v1.0 Category: Subnet Calculator ; Style: distributed
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <arpa/inet.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <unistd.h>

#define SERVER_PORT 8080
#define MAX_CLIENTS 10
#define MAX_REQUEST_SIZE 1024

int clients[MAX_CLIENTS];
int num_clients = 0;

void handle_client(int client_socket) {
    char request[MAX_REQUEST_SIZE];
    memset(request, 0, MAX_REQUEST_SIZE);
    recv(client_socket, request, MAX_REQUEST_SIZE, 0);

    char *ip_str = strtok(request, " ");
    char *subnet_str = strtok(NULL, " ");

    struct in_addr ip;
    inet_pton(AF_INET, ip_str, &ip);

    unsigned char subnet[4];
    inet_pton(AF_INET, subnet_str, subnet);

    char response[MAX_REQUEST_SIZE];
    sprintf(response, "Subnet: %d.%d.%d.%d\n", subnet[0], subnet[1], subnet[2], subnet[3]);

    send(client_socket, response, strlen(response), 0);
    close(client_socket);
}

void accept_connections() {
    int server_socket = socket(AF_INET, SOCK_STREAM, 0);

    struct sockaddr_in server_addr;
    memset(&server_addr, 0, sizeof(server_addr));
    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(SERVER_PORT);
    server_addr.sin_addr.s_addr = htonl(INADDR_ANY);

    bind(server_socket, (struct sockaddr *)&server_addr, sizeof(server_addr));

    listen(server_socket, MAX_CLIENTS);

    printf("Server listening on port %d\n", SERVER_PORT);

    while (1) {
        int client_socket = accept(server_socket, NULL, NULL);

        if (num_clients >= MAX_CLIENTS) {
            close(client_socket);
            continue;
        }

        clients[num_clients++] = client_socket;

        printf("Client connected. Total clients: %d\n", num_clients);
    }
}

int main() {
    int i;

    for (i = 0; i < num_clients; i++) {
        close(clients[i]);
    }

    accept_connections();

    return 0;
}