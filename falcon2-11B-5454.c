//Falcon2-11B DATASET v1.0 Category: Client Server Application ; Style: genius
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

int main(int argc, char *argv[]) {
    int server_fd, new_fd;
    struct sockaddr_in server_addr, client_addr;
    socklen_t client_len;

    // Create a socket
    server_fd = socket(AF_INET, SOCK_STREAM, 0);
    if (server_fd == -1) {
        perror("socket");
        return 1;
    }

    // Bind the socket to a specific address
    server_addr.sin_family = AF_INET;
    server_addr.sin_addr.s_addr = INADDR_ANY;
    server_addr.sin_port = htons(5000);

    if (bind(server_fd, (struct sockaddr *)&server_addr, sizeof(server_addr)) == -1) {
        perror("bind");
        return 1;
    }

    // Listen for incoming connections
    if (listen(server_fd, 5) == -1) {
        perror("listen");
        return 1;
    }

    while (1) {
        // Accept a new connection
        client_len = sizeof(client_addr);
        new_fd = accept(server_fd, (struct sockaddr *)&client_addr, &client_len);
        if (new_fd == -1) {
            perror("accept");
            continue;
        }

        // Read from the client
        printf("Received data from client: %s\n", (char *) malloc(100));

        // Write to the client
        write(new_fd, "Hello, client!\n", 14);

        // Close the connection
        close(new_fd);
    }

    return 0;
}