//Falcon-180B DATASET v1.0 Category: Simple Web Server ; Style: systematic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <unistd.h>
#include <fcntl.h>

#define BUFFER_SIZE 1024
#define PORT 8080
#define MAX_CLIENTS 10
#define TRUE 1
#define FALSE 0
#define SERVER_IP "127.0.0.1"

int main(int argc, char *argv[]) {
    int server_socket, client_socket[MAX_CLIENTS], client_socket_count = 0;
    struct sockaddr_in server_addr, client_addr[MAX_CLIENTS];
    char buffer[BUFFER_SIZE];
    int addrlen, bytes_received, i;

    if ((server_socket = socket(AF_INET, SOCK_STREAM, 0)) == 0) {
        printf("Socket creation failed\n");
        exit(1);
    }

    server_addr.sin_family = AF_INET;
    server_addr.sin_addr.s_addr = inet_addr(SERVER_IP);
    server_addr.sin_port = htons(PORT);

    if (bind(server_socket, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
        printf("Bind failed\n");
        exit(1);
    }

    if (listen(server_socket, MAX_CLIENTS) < 0) {
        printf("Listen failed\n");
        exit(1);
    }

    printf("Web server started on port %d\n", PORT);

    while (TRUE) {
        addrlen = sizeof(client_addr[0]);
        if ((client_socket[client_socket_count] = accept(server_socket, (struct sockaddr *)&client_addr[client_socket_count], &addrlen)) < 0) {
            printf("Accept failed\n");
            exit(1);
        }
        client_socket_count++;
        if (client_socket_count >= MAX_CLIENTS) {
            printf("Maximum number of clients reached\n");
            exit(1);
        }
        printf("Client connected: %s:%d\n", inet_ntoa(client_addr[client_socket_count].sin_addr), ntohs(client_addr[client_socket_count].sin_port));
    }

    return 0;
}