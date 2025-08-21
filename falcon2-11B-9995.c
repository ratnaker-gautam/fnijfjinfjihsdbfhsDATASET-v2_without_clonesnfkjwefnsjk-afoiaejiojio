//Falcon2-11B DATASET v1.0 Category: Simple Web Server ; Style: Alan Turing
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <string.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <netdb.h>

int main(int argc, char *argv[]) {
    int listen_socket, client_socket;
    struct sockaddr_in server_address, client_address;
    int client_address_size = sizeof(client_address);
    char buffer[1024];

    listen_socket = socket(AF_INET, SOCK_STREAM, 0);
    if (listen_socket == -1) {
        perror("socket");
        exit(1);
    }

    server_address.sin_family = AF_INET;
    server_address.sin_addr.s_addr = INADDR_ANY;
    server_address.sin_port = htons(8080);

    if (bind(listen_socket, (struct sockaddr *)&server_address, sizeof(server_address)) == -1) {
        perror("bind");
        exit(1);
    }

    if (listen(listen_socket, 3) == -1) {
        perror("listen");
        exit(1);
    }

    while (1) {
        printf("Waiting for a connection...\n");
        client_socket = accept(listen_socket, (struct sockaddr *)&client_address, &client_address_size);
        if (client_socket == -1) {
            perror("accept");
            continue;
        }

        printf("Connection from %s:%d established\n", inet_ntoa(client_address.sin_addr), ntohs(client_address.sin_port));
        fgets(buffer, sizeof(buffer), stdin);
        send(client_socket, buffer, strlen(buffer), 0);
        close(client_socket);
    }

    close(listen_socket);
    return 0;
}