//Falcon2-11B DATASET v1.0 Category: Chat server ; Style: decentralized
#include <stdio.h>
#include <stdlib.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <netdb.h>

int main() {
    int server_socket;
    struct sockaddr_in server_address;
    int addr_size = sizeof(server_address);

    server_socket = socket(AF_INET, SOCK_STREAM, 0);
    if (server_socket < 0) {
        perror("socket creation error");
        exit(1);
    }

    server_address.sin_family = AF_INET;
    server_address.sin_port = htons(8080); // specify your port number
    server_address.sin_addr.s_addr = INADDR_ANY; // use any available IP address

    bind(server_socket, (struct sockaddr*)&server_address, addr_size);

    listen(server_socket, 5); // listen for up to 5 connections

    int client_socket;
    struct sockaddr_in client_address;
    socklen_t client_size = sizeof(client_address);

    client_socket = accept(server_socket, (struct sockaddr*)&client_address, &client_size);
    if (client_socket < 0) {
        perror("accept connection error");
        exit(1);
    }

    printf("Connected to client.\n");

    char buffer[1024];
    int n = recv(client_socket, buffer, 1024, 0);
    if (n < 0) {
        perror("recv error");
        exit(1);
    }

    printf("Received: %s\n", buffer);

    send(client_socket, buffer, n, 0);

    close(server_socket);
    close(client_socket);

    return 0;
}