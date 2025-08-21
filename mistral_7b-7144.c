//MISTRAL-7B DATASET v1.0 Category: Simple HTTP Proxy ; Style: retro
#include <arpa/inet.h>
#include <netinet/in.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <unistd.h>

#define PROXY_PORT 8080
#define BUFFER_SIZE 4096

bool forward_request(int client_fd, int target_fd) {
    char request[BUFFER_SIZE];
    ssize_t n;

    // Send HTTP request received from client to target server
    n = send(target_fd, "GET /", 4, 0);
    if (n < 0) {
        perror("Error sending request to target server");
        return false;
    }

    // Send client headers to target server
    while ((n = recv(client_fd, request, BUFFER_SIZE, 0)) > 0) {
        if (send(target_fd, request, n, 0) < 0) {
            perror("Error sending headers to target server");
            return false;
        }
    }

    return true;
}

int main() {
    int listener_fd, client_fd, target_fd;
    struct sockaddr_in listener_addr, client_addr, target_addr;

    // Initialize variables
    listener_fd = socket(AF_INET, SOCK_STREAM, 0);
    memset(&listener_addr, 0, sizeof(listener_addr));
    memset(&client_addr, 0, sizeof(client_addr));
    memset(&target_addr, 0, sizeof(target_addr));

    // Configure listener socket
    listener_addr.sin_family = AF_INET;
    listener_addr.sin_port = htons(PROXY_PORT);
    listener_addr.sin_addr.s_addr = INADDR_ANY;

    // Bind listener socket to address and port
    if (bind(listener_fd, (struct sockaddr *)&listener_addr, sizeof(listener_addr)) < 0) {
        perror("Error binding listener socket");
        exit(EXIT_FAILURE);
    }

    // Listen for incoming connections
    listen(listener_fd, 1);

    printf("Retro Proxy Server started on port %d\n", PROXY_PORT);

    while (true) {
        // Accept incoming client connection
        client_fd = accept(listener_fd, (struct sockaddr *)&client_addr, NULL);
        printf("Accepted connection from %s\n", inet_ntoa(client_addr.sin_addr));

        // Connect to target server
        target_fd = socket(AF_INET, SOCK_STREAM, 0);
        target_addr.sin_family = AF_INET;
        target_addr.sin_port = htons(80); // Default HTTP port
        inet_aton("127.0.0.1", &target_addr.sin_addr);

        if (connect(target_fd, (struct sockaddr *)&target_addr, sizeof(target_addr)) < 0) {
            perror("Error connecting to target server");
            close(client_fd);
            continue;
        }

        // Forward request to target server
        if (!forward_request(client_fd, target_fd)) {
            close(client_fd);
            close(target_fd);
            continue;
        }

        // Read data from target server and send it to client
        char buffer[BUFFER_SIZE];
        ssize_t n;
        while ((n = recv(target_fd, buffer, BUFFER_SIZE, 0)) > 0) {
            send(client_fd, buffer, n, 0);
        }

        // Close all file descriptors when done
        close(client_fd);
        close(target_fd);
    }

    close(listener_fd);

    return EXIT_SUCCESS;
}