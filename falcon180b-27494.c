//Falcon-180B DATASET v1.0 Category: Socket programming ; Style: grateful
// This is a C Socket programming example program that demonstrates the use of sockets for client-server communication.

#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <errno.h>
#include <unistd.h>
#include <arpa/inet.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>

int main() {
    int client_socket, new_socket, valread, sd;
    struct sockaddr_in serv_addr, cli_addr;
    char buffer[1024];
    int addrlen = sizeof(cli_addr);

    // Create socket
    if ((client_socket = socket(AF_INET, SOCK_STREAM, 0)) == 0) {
        printf("socket failed");
        exit(EXIT_FAILURE);
    }

    // Set server address
    serv_addr.sin_family = AF_INET;
    serv_addr.sin_addr.s_addr = inet_addr("127.0.0.1");
    serv_addr.sin_port = htons(8080);

    // Connect to server
    if (connect(client_socket, (struct sockaddr *)&serv_addr, sizeof(serv_addr)) < 0) {
        printf("Connection failed");
        exit(EXIT_FAILURE);
    }

    printf("Connected to server\n");

    // Receive data from server
    while (1) {
        memset(buffer, 0, sizeof(buffer));
        valread = read(client_socket, buffer, sizeof(buffer));
        if (valread <= 0) {
            printf("Connection closed by server\n");
            close(client_socket);
            exit(EXIT_SUCCESS);
        }
        printf("Received data: %s", buffer);
    }

    close(client_socket);
    return 0;
}

// This is a C Socket programming example program that demonstrates the use of sockets for client-server communication.