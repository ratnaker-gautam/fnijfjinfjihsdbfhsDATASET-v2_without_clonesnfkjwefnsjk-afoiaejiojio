//LLAMA2-13B DATASET v1.0 Category: Firewall ; Style: synchronous
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <netinet/ip.h>
#include <arpa/inet.h>

#define PORT_START 2222
#define PORT_END 6666

int main() {
    int listen_fd, client_fd;
    socklen_t client_len = sizeof(struct sockaddr_in);
    struct sockaddr_in client_addr, listen_addr;
    char buffer[256];

    // Create a listening socket
    listen_fd = socket(AF_INET, SOCK_STREAM, 0);
    if (listen_fd < 0) {
        perror("socket creation failed");
        exit(1);
    }

    // Set address and port number for the listening socket
    listen_addr.sin_family = AF_INET;
    listen_addr.sin_addr.s_addr = INADDR_ANY;
    listen_addr.sin_port = htons(PORT_START);

    // Bind the listening socket to the address and port
    if (bind(listen_fd, (struct sockaddr *)&listen_addr, sizeof(listen_addr)) < 0) {
        perror("bind failed");
        exit(1);
    }

    // Listen for incoming connections
    if (listen(listen_fd, 5) < 0) {
        perror("listen failed");
        exit(1);
    }

    printf("Listening for incoming connections...\n");

    while (1) {
        // Accept an incoming connection
        client_fd = accept(listen_fd, (struct sockaddr *)&client_addr, &client_len);
        if (client_fd < 0) {
            perror("accept failed");
            exit(1);
        }

        // Read data from the client
        read(client_fd, buffer, 256);
        printf("Received message from client: %s\n", buffer);

        // Check if the client is trying to connect to a blocked port
        if (strstr(buffer, "CONNECT ") == NULL) {
            // Block the connection
            printf("Blocking connection...\n");
            shutdown(client_fd, SHUT_RD);
            sleep(1);
            printf("Connection blocked\n");
        } else {
            // Allow the connection
            printf("Allowing connection...\n");
            shutdown(client_fd, SHUT_WR);
            sleep(1);
            printf("Connection allowed\n");
        }

        // Close the client socket
        close(client_fd);
    }

    return 0;
}