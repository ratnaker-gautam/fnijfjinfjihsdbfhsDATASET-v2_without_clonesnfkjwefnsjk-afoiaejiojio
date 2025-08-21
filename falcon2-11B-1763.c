//Falcon2-11B DATASET v1.0 Category: Browser Plugin ; Style: standalone
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

// Plugin main function
void plugin_main(void) {
    // Create a TCP socket
    int socket_fd = socket(AF_INET, SOCK_STREAM, 0);
    if (socket_fd == -1) {
        perror("Error opening socket");
        exit(EXIT_FAILURE);
    }

    // Set socket options
    int optval = 1;
    if (setsockopt(socket_fd, SOL_SOCKET, SO_REUSEADDR, &optval, sizeof(optval)) == -1) {
        perror("Error setting socket option");
        exit(EXIT_FAILURE);
    }

    // Set socket address
    struct sockaddr_in server_addr;
    memset(&server_addr, 0, sizeof(server_addr));
    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(8080);
    if (inet_pton(AF_INET, "127.0.0.1", &server_addr.sin_addr) == 1) {
        if (bind(socket_fd, (struct sockaddr*)&server_addr, sizeof(server_addr)) == -1) {
            perror("Error binding to socket");
            exit(EXIT_FAILURE);
        }
        if (listen(socket_fd, 5) == -1) {
            perror("Error listening on socket");
            exit(EXIT_FAILURE);
        }
    }

    // Accept incoming connections
    struct sockaddr_in client_addr;
    socklen_t client_addr_len = sizeof(client_addr);
    int client_fd = accept(socket_fd, (struct sockaddr*)&client_addr, &client_addr_len);
    if (client_fd == -1) {
        perror("Error accepting connection");
        exit(EXIT_FAILURE);
    }

    // Handle incoming data
    char buffer[1024];
    ssize_t bytes_read = recv(client_fd, buffer, sizeof(buffer), 0);
    if (bytes_read == -1) {
        perror("Error reading data");
        exit(EXIT_FAILURE);
    }

    // Print received data
    printf("%s", buffer);
    fflush(stdout);

    // Close socket
    close(client_fd);
    close(socket_fd);
}

int main(int argc, char *argv[]) {
    plugin_main();
    return 0;
}