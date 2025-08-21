//Falcon2-11B DATASET v1.0 Category: Simple HTTP Proxy ; Style: complex
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define PORT 8080

int main() {
    int server_fd, client_fd, i;
    struct sockaddr_in server_addr, client_addr;
    char buf[4096];

    if ((server_fd = socket(AF_INET, SOCK_STREAM, 0)) < 0) {
        perror("socket");
        exit(EXIT_FAILURE);
    }

    server_addr.sin_family = AF_INET;
    server_addr.sin_addr.s_addr = INADDR_ANY;
    server_addr.sin_port = htons(PORT);

    if (bind(server_fd, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
        perror("bind");
        exit(EXIT_FAILURE);
    }

    if (listen(server_fd, 5) < 0) {
        perror("listen");
        exit(EXIT_FAILURE);
    }

    while (1) {
        int new_fd = accept(server_fd, (struct sockaddr *)&client_addr, &i);

        if (new_fd < 0) {
            perror("accept");
            exit(EXIT_FAILURE);
        }

        printf("Got a new connection from %s:%d\n", inet_ntoa(client_addr.sin_addr), ntohs(client_addr.sin_port));

        // Read data from client
        while ((i = read(new_fd, buf, sizeof(buf))) > 0) {
            printf("Received %d bytes from %s:%d\n", i, inet_ntoa(client_addr.sin_addr), ntohs(client_addr.sin_port));

            // Send data to server
            if (send(server_fd, buf, i, 0) < 0) {
                perror("send");
                exit(EXIT_FAILURE);
            }
        }

        // Close the connection with client
        close(new_fd);
    }

    close(server_fd);
    return 0;
}