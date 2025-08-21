//Falcon-180B DATASET v1.0 Category: Socket programming ; Style: realistic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define PORT 8080
#define BACKLOG 5

void error_handling(char *message);

int main(int argc, char *argv[]) {
    int listen_fd, conn_fd;
    struct sockaddr_in serv_addr, cli_addr;
    socklen_t cli_size;
    char buffer[1024];

    // Create socket
    listen_fd = socket(AF_INET, SOCK_STREAM, 0);
    if (listen_fd == -1)
        error_handling("socket failed");

    puts("Socket created");

    // Set up server address structure
    memset(&serv_addr, 0, sizeof(serv_addr));
    serv_addr.sin_family = AF_INET;
    serv_addr.sin_addr.s_addr = INADDR_ANY;
    serv_addr.sin_port = htons(PORT);

    // Bind to port
    if (bind(listen_fd, (struct sockaddr *)&serv_addr, sizeof(serv_addr)) < 0)
        error_handling("bind failed");

    puts("Server bound to port");

    // Listen for connections
    if (listen(listen_fd, BACKLOG) < 0)
        error_handling("listen");

    puts("Server listening for connections");

    // Accept a connection
    cli_size = sizeof(cli_addr);
    conn_fd = accept(listen_fd, (struct sockaddr *)&cli_addr, &cli_size);
    if (conn_fd < 0)
        error_handling("accept");

    puts("Connection accepted");

    // Send welcome message to client
    send(conn_fd, "Welcome to the server!\n", strlen("Welcome to the server!\n"), 0);

    // Receive message from client
    memset(buffer, 0, sizeof(buffer));
    if (recv(conn_fd, buffer, sizeof(buffer), 0) < 0)
        error_handling("recv");

    puts("Message received from client:");
    puts(buffer);

    // Close connections
    close(listen_fd);
    close(conn_fd);

    return 0;
}

void error_handling(char *message) {
    perror(message);
    exit(1);
}