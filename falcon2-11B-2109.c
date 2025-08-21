//Falcon2-11B DATASET v1.0 Category: Client Server Application ; Style: calm
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <string.h>
#include <netdb.h>

#define PORT 8080
#define BUFFER_SIZE 1024

int main() {
    int server_socket, client_socket, n;
    char buffer[BUFFER_SIZE];
    struct sockaddr_in server_address, client_address;

    if (socket(AF_INET, SOCK_STREAM, 0) < 0) {
        perror("socket");
        exit(1);
    }

    server_address.sin_family = AF_INET;
    server_address.sin_addr.s_addr = INADDR_ANY;
    server_address.sin_port = htons(PORT);

    if (bind(server_socket, (struct sockaddr*)&server_address, sizeof(server_address)) < 0) {
        perror("bind");
        exit(1);
    }

    listen(server_socket, 5);

    while (1) {
        client_socket = accept(server_socket, (struct sockaddr*)&client_address, (socklen_t*)&n);

        if (client_socket < 0) {
            perror("accept");
            exit(1);
        }

        printf("Connection established with client\n");

        while ((n = read(client_socket, buffer, BUFFER_SIZE)) > 0) {
            printf("%s", buffer);
            send(client_socket, buffer, n, 0);
        }

        close(client_socket);
    }

    close(server_socket);
    return 0;
}