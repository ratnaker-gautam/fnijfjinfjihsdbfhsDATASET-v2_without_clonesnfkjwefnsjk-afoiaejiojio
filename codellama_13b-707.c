//Code Llama-13B DATASET v1.0 Category: Checksum Calculator ; Style: multiplayer
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define PORT 8080
#define MAX_BUFFER_SIZE 1024

void error(const char *msg) {
    perror(msg);
    exit(1);
}

int main(int argc, char *argv[]) {
    int sockfd, new_fd;
    struct sockaddr_in serv_addr, cli_addr;
    socklen_t cli_len = sizeof(cli_addr);
    char buffer[MAX_BUFFER_SIZE];
    int n;

    // Create a socket
    if ((sockfd = socket(AF_INET, SOCK_STREAM, 0)) == 0) {
        error("socket() failed");
    }

    // Setup address structure
    memset(&serv_addr, 0, sizeof(serv_addr));
    serv_addr.sin_family = AF_INET;
    serv_addr.sin_addr.s_addr = INADDR_ANY;
    serv_addr.sin_port = htons(PORT);

    // Bind to the socket
    if (bind(sockfd, (struct sockaddr *)&serv_addr, sizeof(serv_addr)) < 0) {
        error("bind() failed");
    }

    // Listen for incoming connections
    if (listen(sockfd, 3) < 0) {
        error("listen() failed");
    }

    // Accept incoming connections
    if ((new_fd = accept(sockfd, (struct sockaddr *)&cli_addr, &cli_len)) < 0) {
        error("accept() failed");
    }

    // Receive data from the client
    if ((n = read(new_fd, buffer, MAX_BUFFER_SIZE)) < 0) {
        error("read() failed");
    }

    // Calculate checksum
    unsigned long checksum = 0;
    for (int i = 0; i < n; i++) {
        checksum += buffer[i];
    }

    // Send checksum to client
    if (write(new_fd, &checksum, sizeof(checksum)) < 0) {
        error("write() failed");
    }

    // Close connection
    if (close(new_fd) < 0) {
        error("close() failed");
    }

    return 0;
}