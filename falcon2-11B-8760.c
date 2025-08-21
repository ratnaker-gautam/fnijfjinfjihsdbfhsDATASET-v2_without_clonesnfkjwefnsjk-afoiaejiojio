//Falcon2-11B DATASET v1.0 Category: Simple Web Server ; Style: Ada Lovelace
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>

int main() {
    int server_fd, client_fd, port_no;
    struct sockaddr_in server_addr, client_addr;
    char buffer[1024];
    int addr_len;

    /* Create the socket and listen for incoming connections */
    if ((server_fd = socket(AF_INET, SOCK_STREAM, 0)) == -1) {
        perror("Socket creation failed");
        exit(EXIT_FAILURE);
    }

    if (bind(server_fd, (struct sockaddr *)&server_addr, sizeof(server_addr)) == -1) {
        perror("Binding failed");
        exit(EXIT_FAILURE);
    }

    if (listen(server_fd, 5) == -1) {
        perror("Listen failed");
        exit(EXIT_FAILURE);
    }

    printf("Listening for connections...\n");

    /* Accept a connection from a client */
    while (1) {
        if ((client_fd = accept(server_fd, (struct sockaddr *)&client_addr, &addr_len)) == -1) {
            perror("Accept failed");
            exit(EXIT_FAILURE);
        }

        printf("Accepted connection from %s\n", inet_ntoa(client_addr.sin_addr));

        /* Read data from the client */
        if (read(client_fd, buffer, sizeof(buffer)) == -1) {
            perror("Read failed");
            exit(EXIT_FAILURE);
        }

        printf("Received data: %s\n", buffer);

        /* Write data back to the client */
        if (write(client_fd, "Hello, world!", strlen("Hello, world!") + 1) == -1) {
            perror("Write failed");
            exit(EXIT_FAILURE);
        }

        close(client_fd);
    }

    return 0;
}