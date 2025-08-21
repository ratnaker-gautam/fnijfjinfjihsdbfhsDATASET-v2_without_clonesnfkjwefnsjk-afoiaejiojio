//Falcon2-11B DATASET v1.0 Category: Socket programming ; Style: imaginative
#include <stdio.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

int main() {
    int server_socket = 0;
    int client_socket = 0;
    struct sockaddr_in server_addr, client_addr;
    int server_port = 8080;
    char buffer[1024];
    int n;

    // Create a socket
    server_socket = socket(AF_INET, SOCK_STREAM, 0);
    if (server_socket < 0) {
        perror("socket");
        return -1;
    }

    // Set up the address for the socket
    server_addr.sin_family = AF_INET;
    server_addr.sin_addr.s_addr = INADDR_ANY;
    server_addr.sin_port = htons(server_port);
    if (bind(server_socket, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
        perror("bind");
        return -1;
    }

    // Start listening on the socket
    listen(server_socket, 5);
    if (listen(server_socket, 5) < 0) {
        perror("listen");
        return -1;
    }

    printf("Waiting for a connection...\n");

    client_socket = accept(server_socket, (struct sockaddr *)&client_addr, &n);
    if (client_socket < 0) {
        perror("accept");
        return -1;
    }

    printf("Connected by client with address: %s\n", inet_ntoa(client_addr.sin_addr));

    while ((n = recv(client_socket, buffer, 1024, 0)) > 0) {
        printf("%s", buffer);
        send(client_socket, buffer, n, 0);
    }

    close(client_socket);
    return 0;
}