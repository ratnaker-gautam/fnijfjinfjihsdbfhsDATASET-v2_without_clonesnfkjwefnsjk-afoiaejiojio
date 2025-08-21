//Falcon-180B DATASET v1.0 Category: Smart home automation ; Style: ephemeral
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/socket.h>
#include <arpa/inet.h>
#include <errno.h>

#define BUF_SIZE 1024

void error_handling(char *message) {
    perror(message);
    exit(1);
}

int main(int argc, char **argv) {
    int listen_fd, conn_fd, opt = 1;
    struct sockaddr_in serv_addr, cli_addr;
    char buffer[BUF_SIZE];

    // Create socket
    if ((listen_fd = socket(AF_INET, SOCK_STREAM, 0)) == 0)
        error_handling("socket failed");

    if (setsockopt(listen_fd, SOL_SOCKET, SO_REUSEADDR | SO_REUSEPORT, &opt, sizeof(opt)))
        error_handling("setsockopt");

    // Set up server address structure
    serv_addr.sin_family = AF_INET;
    serv_addr.sin_addr.s_addr = INADDR_ANY;
    serv_addr.sin_port = htons(8080);

    // Bind to address and port
    if (bind(listen_fd, (struct sockaddr *)&serv_addr, sizeof(serv_addr)) < 0)
        error_handling("bind failed");

    // Listen for incoming connections
    if (listen(listen_fd, 5) < 0)
        error_handling("listen");

    while (1) {
        // Accept a connection
        if ((conn_fd = accept(listen_fd, (struct sockaddr *)&cli_addr, sizeof(cli_addr))) < 0)
            error_handling("accept");

        printf("New connection from %s:%d\n", inet_ntoa(cli_addr.sin_addr), ntohs(cli_addr.sin_port));

        // Handle client request
        while (1) {
            memset(buffer, 0, BUF_SIZE);
            if (recv(conn_fd, buffer, BUF_SIZE, 0) <= 0) {
                printf("Client disconnected\n");
                close(conn_fd);
                break;
            }

            printf("Received message: %s\n", buffer);

            // Smart home automation code goes here

            send(conn_fd, buffer, strlen(buffer), 0);
        }
    }

    return 0;
}