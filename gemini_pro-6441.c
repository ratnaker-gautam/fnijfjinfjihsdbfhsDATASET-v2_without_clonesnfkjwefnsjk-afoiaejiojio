//GEMINI-pro DATASET v1.0 Category: Socket programming ; Style: realistic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/socket.h>
#include <sys/types.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <signal.h>

#define BUF_SIZE 1024

void sigint_handler(int sig) {
    printf("Caught SIGINT, cleaning up and exiting\n");
    exit(0);
}

int main() {
    // Initialize variables
    int server_fd, client_fd;
    struct sockaddr_in server_addr, client_addr;
    char buf[BUF_SIZE];
    int addr_len;

    // Create a TCP socket
    server_fd = socket(AF_INET, SOCK_STREAM, 0);
    if (server_fd == -1) {
        perror("socket() failed");
        exit(1);
    }

    // Register a signal handler for SIGINT (Ctrl+C)
    signal(SIGINT, sigint_handler);

    // Set up the server address
    memset(&server_addr, 0, sizeof(server_addr));
    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(8080);
    server_addr.sin_addr.s_addr = INADDR_ANY;

    // Bind the socket to the server address
    if (bind(server_fd, (struct sockaddr *)&server_addr, sizeof(server_addr)) == -1) {
        perror("bind() failed");
        exit(1);
    }

    // Listen for incoming connections
    if (listen(server_fd, 5) == -1) {
        perror("listen() failed");
        exit(1);
    }

    while (1) {
        // Accept incoming connections
        addr_len = sizeof(client_addr);
        client_fd = accept(server_fd, (struct sockaddr *)&client_addr, &addr_len);
        if (client_fd == -1) {
            perror("accept() failed");
            continue;
        }

        // Read data from the client
        memset(buf, 0, BUF_SIZE);
        int nbytes = read(client_fd, buf, BUF_SIZE - 1);
        if (nbytes == 0) {
            printf("Client closed connection\n");
            close(client_fd);
            continue;
        } else if (nbytes == -1) {
            perror("read() failed");
            close(client_fd);
            continue;
        }

        // Process the client's request
        buf[nbytes] = '\0';
        printf("Received request: %s\n", buf);
        char response[BUF_SIZE];
        sprintf(response, "HTTP/1.1 200 OK\nContent-Type: text/plain\n\nHello, world!\n");

        // Send the response to the client
        if (write(client_fd, response, strlen(response)) == -1) {
            perror("write() failed");
            close(client_fd);
            continue;
        }

        // Close the client connection
        close(client_fd);
    }

    // Close the server socket
    close(server_fd);

    return 0;
}