//Falcon2-11B DATASET v1.0 Category: Client Server Application ; Style: ultraprecise
#include <stdio.h>
#include <stdlib.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <string.h>

#define PORT 8080
#define BUFFER_SIZE 1024

void error(const char *msg) {
    perror(msg);
    exit(1);
}

int main(int argc, char *argv[]) {
    int server_fd, conn_fd, n;
    struct sockaddr_in serv_addr, cli_addr;
    char buffer[BUFFER_SIZE];

    // Create socket
    if ((server_fd = socket(AF_INET, SOCK_STREAM, 0)) == -1)
        error("ERROR opening socket");

    // Set socket options
    if (setsockopt(server_fd, SOL_SOCKET, SO_REUSEADDR, &(int){1}, sizeof(int)) == -1)
        error("ERROR setting socket options");

    // Prepare server address structure
    bzero((char *) &serv_addr, sizeof(serv_addr));
    serv_addr.sin_family = AF_INET;
    serv_addr.sin_addr.s_addr = INADDR_ANY;
    serv_addr.sin_port = htons(PORT);

    // Bind socket to local address
    if (bind(server_fd, (struct sockaddr *) &serv_addr, sizeof(serv_addr)) == -1)
        error("ERROR on binding");

    // Listen for incoming connections
    if (listen(server_fd, 3) == -1)
        error("ERROR on listen");

    while (1) {
        // Accept incoming connection
        if ((conn_fd = accept(server_fd, (struct sockaddr *) &cli_addr, &n)) == -1)
            error("ERROR on accept");

        printf("Connection from %s\n", inet_ntoa(cli_addr.sin_addr));

        // Receive message from client
        bzero(buffer, BUFFER_SIZE);
        n = recv(conn_fd, buffer, BUFFER_SIZE, 0);
        if (n <= 0)
            error("ERROR receiving data");

        // Send message back to client
        n = send(conn_fd, buffer, BUFFER_SIZE, 0);
        if (n <= 0)
            error("ERROR sending data");

        // Close connection
        close(conn_fd);
    }

    close(server_fd);
    return 0;
}