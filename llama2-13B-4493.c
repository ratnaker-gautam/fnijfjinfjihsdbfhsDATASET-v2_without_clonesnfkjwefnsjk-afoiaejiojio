//LLAMA2-13B DATASET v1.0 Category: Firewall ; Style: synchronous
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <netinet/ip.h>
#include <arpa/inet.h>
#include <sys/types.h>
#include <net/if.h>
#include <sys/select.h>
#include <time.h>

#define PORT_80 80
#define PORT_22 22

int main(void) {
    int listen_fd, client_fd;
    socklen_t client_len = sizeof(struct sockaddr_in);
    struct sockaddr_in client_addr;
    char buffer[256];

    // Create a listening socket
    listen_fd = socket(AF_INET, SOCK_STREAM, 0);
    if (listen_fd < 0) {
        perror("socket failed");
        exit(EXIT_FAILURE);
    }

    // Set up the listening address and port
    client_addr.sin_family = AF_INET;
    client_addr.sin_addr.s_addr = INADDR_ANY;
    client_addr.sin_port = htons(PORT_80);

    // Bind the listening socket to the address and port
    if (bind(listen_fd, (struct sockaddr *)&client_addr, sizeof(client_addr)) < 0) {
        perror("bind failed");
        exit(EXIT_FAILURE);
    }

    // Listen for incoming connections
    if (listen(listen_fd, 3) < 0) {
        perror("listen failed");
        exit(EXIT_FAILURE);
    }

    printf("Listening for incoming connections...\n");

    while (1) {
        // Accept an incoming connection
        client_fd = accept(listen_fd, (struct sockaddr *)&client_addr, &client_len);
        if (client_fd < 0) {
            perror("accept failed");
            continue;
        }

        // Check if the incoming connection is on port 80 (HTTP) or 22 (SSH)
        if (ntohs(client_addr.sin_port) == PORT_80 || ntohs(client_addr.sin_port) == PORT_22) {
            // Block the incoming connection and log the packet
            if (ntohs(client_addr.sin_port) == PORT_80) {
                printf("Blocking incoming HTTP connection from %s\n", inet_ntoa(client_addr.sin_addr));
            } else {
                printf("Blocking incoming SSH connection from %s\n", inet_ntoa(client_addr.sin_addr));
            }
            send(client_fd, "Blocked incoming connection\n", 13, 0);
            close(client_fd);
        } else {
            // Allow the incoming connection
            printf("Allowing incoming connection from %s\n", inet_ntoa(client_addr.sin_addr));
            close(client_fd);
        }
    }

    return 0;
}