//LLAMA2-13B DATASET v1.0 Category: Firewall ; Style: intelligent
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <sys/socket.h>
#include <netinet/ip.h>
#include <arpa/inet.h>

#define PORT 8080

int main() {
    int listen_fd, client_fd;
    struct sockaddr_in server, client;
    socklen_t client_len = sizeof(client);
    char buffer[256];

    // Create a listening socket
    listen_fd = socket(AF_INET, SOCK_STREAM, 0);
    if (listen_fd < 0) {
        perror("socket creation failed");
        exit(EXIT_FAILURE);
    }

    // Set address and port number
    server.sin_family = AF_INET;
    server.sin_addr.s_addr = INADDR_ANY;
    server.sin_port = htons(PORT);

    // Bind the socket to the address and port
    if (bind(listen_fd, (struct sockaddr *)&server, sizeof(server)) < 0) {
        perror("bind failed");
        exit(EXIT_FAILURE);
    }

    // Listen for incoming connections
    if (listen(listen_fd, 5) < 0) {
        perror("listen failed");
        exit(EXIT_FAILURE);
    }

    printf("Listening for incoming connections...\n");

    while (1) {
        // Accept an incoming connection
        client_fd = accept(listen_fd, (struct sockaddr *)&client, &client_len);
        if (client_fd < 0) {
            perror("accept failed");
            continue;
        }

        // Read data from the client
        read(client_fd, buffer, 256);
        printf("Client message: %s\n", buffer);

        // Check if the message is "SHUTDOWN"
        if (strcmp(buffer, "SHUTDOWN") == 0) {
            // Close the client socket and exit
            close(client_fd);
            printf("Client shutdown request received, exiting...\n");
            break;
        }

        // If the message is not "SHUTDOWN", send a "SHUTDOWN" message back to the client
        else {
            char *message = "SHUTDOWN";
            send(client_fd, message, strlen(message), 0);
        }
    }

    // Close the listening socket
    close(listen_fd);

    return 0;
}