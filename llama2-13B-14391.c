//LLAMA2-13B DATASET v1.0 Category: Firewall ; Style: intelligent
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <netinet/ip.h>
#include <arpa/inet.h>
#include <fcntl.h>
#include <unistd.h>

#define PORT 8080

int main() {
    int listen_fd, client_fd;
    struct sockaddr_in server, client;
    socklen_t client_len = sizeof(client);
    char buffer[256];

    // Create a TCP socket
    listen_fd = socket(AF_INET, SOCK_STREAM, 0);
    if (listen_fd < 0) {
        perror("Socket creation failed");
        exit(1);
    }

    // Set address and port number
    server.sin_family = AF_INET;
    server.sin_addr.s_addr = INADDR_ANY;
    server.sin_port = htons(PORT);

    // Bind the socket to the address and port
    if (bind(listen_fd, (struct sockaddr *)&server, sizeof(server)) < 0) {
        perror("Binding failed");
        exit(1);
    }

    // Listen for incoming connections
    if (listen(listen_fd, 3) < 0) {
        perror("Listening failed");
        exit(1);
    }

    printf("Listening on port %d...\n", PORT);

    while (1) {
        // Accept an incoming connection
        client_fd = accept(listen_fd, (struct sockaddr *)&client, &client_len);
        if (client_fd < 0) {
            perror("Accept failed");
            continue;
        }

        // Read data from the client
        read(client_fd, buffer, 256);
        printf("Client message: %s\n", buffer);

        // Check if the message is a valid command
        if (strstr(buffer, "SHUTDOWN") != NULL) {
            printf("Shutting down...\n");
            close(listen_fd);
            close(client_fd);
            exit(0);
        } else if (strstr(buffer, "REBOOT") != NULL) {
            printf("Rebooting...\n");
            system("reboot");
            close(listen_fd);
            close(client_fd);
            exit(0);
        } else {
            printf("Invalid command. Try again? (y/n) ");
            char response = getchar();
            if (response == 'y' || response == 'Y') {
                printf("Okay, continue...\n");
            } else {
                printf("Goodbye! \n");
                close(listen_fd);
                close(client_fd);
                exit(0);
            }
        }
    }

    return 0;
}