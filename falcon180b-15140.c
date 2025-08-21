//Falcon-180B DATASET v1.0 Category: TCP/IP Programming ; Style: standalone
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <arpa/inet.h>
#include <unistd.h>

#define PORT 8080
#define BACKLOG 5
#define BUFFER_SIZE 1024

void error_handling(char *message);

int main(int argc, char **argv) {
    int listen_fd, conn_fd;
    struct sockaddr_in serv_addr, cli_addr;
    int opt = 1;
    char buffer[BUFFER_SIZE];

    // Create socket
    if ((listen_fd = socket(AF_INET, SOCK_STREAM, 0)) == 0) {
        error_handling("socket failed");
    }

    // Set options on the socket
    if (setsockopt(listen_fd, SOL_SOCKET, SO_REUSEADDR | SO_REUSEPORT, &opt, sizeof(opt))) {
        error_handling("setsockopt");
    }

    // Fill in server address structure
    memset(&serv_addr, 0, sizeof(serv_addr));
    serv_addr.sin_family = AF_INET;
    serv_addr.sin_addr.s_addr = INADDR_ANY;
    serv_addr.sin_port = htons(PORT);

    // Bind the socket
    if (bind(listen_fd, (struct sockaddr *)&serv_addr, sizeof(serv_addr)) < 0) {
        error_handling("bind failed");
    }

    // Listen for incoming connections
    if (listen(listen_fd, BACKLOG) < 0) {
        error_handling("listen");
    }

    printf("Server is listening on port %d\n", PORT);

    while (1) {
        // Accept a connection
        socklen_t clilen = sizeof(cli_addr);
        if ((conn_fd = accept(listen_fd, (struct sockaddr *)&cli_addr, &clilen)) < 0) {
            error_handling("accept");
        }

        printf("New connection from %s:%d\n", inet_ntoa(cli_addr.sin_addr), ntohs(cli_addr.sin_port));

        // Send welcome message to client
        send(conn_fd, "Welcome to the server!\n", strlen("Welcome to the server!\n"), 0);

        // Receive data from client
        memset(buffer, 0, BUFFER_SIZE);
        if (recv(conn_fd, buffer, BUFFER_SIZE, 0) <= 0) {
            error_handling("recv");
        }

        // Print received data
        printf("Received data: %s\n", buffer);

        // Close connection
        close(conn_fd);
    }

    return 0;
}

void error_handling(char *message) {
    perror(message);
    exit(1);
}