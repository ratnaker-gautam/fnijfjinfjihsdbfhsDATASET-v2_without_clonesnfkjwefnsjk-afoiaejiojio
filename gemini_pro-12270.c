//GEMINI-pro DATASET v1.0 Category: Socket programming ; Style: realistic
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <errno.h>

// Function to handle error
void error_handler(char *msg) {
    perror(msg);
    exit(EXIT_FAILURE);
}

int main() {
    int listen_fd, conn_fd;
    struct sockaddr_in serv_addr;
    char buffer[1024];

    // Create a socket
    listen_fd = socket(AF_INET, SOCK_STREAM, 0);
    if (listen_fd < 0) {
        error_handler("socket() failed");
    }

    // Set the server address
    memset(&serv_addr, 0, sizeof(serv_addr));
    serv_addr.sin_family = AF_INET;
    serv_addr.sin_port = htons(8080);
    serv_addr.sin_addr.s_addr = INADDR_ANY;

    // Bind the socket to the server address
    if (bind(listen_fd, (struct sockaddr *) &serv_addr, sizeof(serv_addr)) < 0) {
        error_handler("bind() failed");
    }

    // Start listening for incoming connections
    if (listen(listen_fd, SOMAXCONN) < 0) {
        error_handler("listen() failed");
    }

    // Accept an incoming connection
    conn_fd = accept(listen_fd, (struct sockaddr *) NULL, NULL);
    if (conn_fd < 0) {
        error_handler("accept() failed");
    }

    // Receive data from the client
    int nbytes;
    while ((nbytes = recv(conn_fd, buffer, sizeof(buffer), 0)) > 0) {
        // Process the received data
        printf("Received data: %s\n", buffer);

        // Send data back to the client
        if (send(conn_fd, buffer, nbytes, 0) < 0) {
            error_handler("send() failed");
        }
    }

    // Close the connection
    close(conn_fd);
    close(listen_fd);

    return 0;
}