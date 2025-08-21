//LLAMA2-13B DATASET v1.0 Category: Firewall ; Style: authentic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <netinet/ip.h>
#include <arpa/inet.h>

#define PORT 8080

int main(int argc, char *argv[]) {
    int listen_fd, client_fd;
    struct sockaddr_in server, client;
    socklen_t client_len = sizeof(struct sockaddr_in);
    char buffer[256];

    // Create a listening socket
    listen_fd = socket(AF_INET, SOCK_STREAM, 0);
    if (listen_fd == -1) {
        perror("socket failed");
        exit(EXIT_FAILURE);
    }

    // Set up the server address
    memset(&server, 0, sizeof(server));
    server.sin_family = AF_INET;
    server.sin_addr.s_addr = INADDR_ANY;
    server.sin_port = htons(PORT);

    // Bind the socket to the address and port
    if (bind(listen_fd, (struct sockaddr *)&server, sizeof(server)) < 0) {
        perror("bind failed");
        exit(EXIT_FAILURE);
    }

    // Listen for incoming connections
    if (listen(listen_fd, 3) < 0) {
        perror("listen failed");
        exit(EXIT_FAILURE);
    }

    printf("Listening on port %d...\n", PORT);

    while (1) {
        // Accept an incoming connection
        client_fd = accept(listen_fd, (struct sockaddr *)&client, &client_len);
        if (client_fd == -1) {
            perror("accept failed");
            exit(EXIT_FAILURE);
        }

        // Read data from the client
        read(client_fd, buffer, 256);

        // Check if the incoming data is an ICMP packet
        if (buffer[0] == 0x08 && buffer[1] == 0x00) {
            // If it is, send a custom error message back to the client
            char *message = "ICMP packets are not allowed";
            send(client_fd, message, strlen(message), 0);
        } else {
            // If it's not an ICMP packet, allow the connection
            printf("Connection accepted from %s\n", inet_ntoa(client.sin_addr));
        }

        // Close the client connection
        close(client_fd);
    }

    return 0;
}