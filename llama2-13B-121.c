//LLAMA2-13B DATASET v1.0 Category: Firewall ; Style: happy
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <netinet/ip.h>
#include <arpa/inet.h>

#define MAX_CONNECTIONS 100

struct connection {
    int sock;
    struct sockaddr_in client_addr;
};

int main() {
    int listen_sock, client_sock;
    struct sockaddr_in listen_addr, client_addr;
    socklen_t client_len = sizeof(client_addr);
    char buffer[256];

    // Create a listening socket
    listen_sock = socket(AF_INET, SOCK_STREAM, 0);
    if (listen_sock < 0) {
        perror("Socket creation failed");
        exit(EXIT_FAILURE);
    }

    // Set up the listening address
    memset(&listen_addr, 0, sizeof(listen_addr));
    listen_addr.sin_family = AF_INET;
    listen_addr.sin_addr.s_addr = INADDR_ANY;
    listen_addr.sin_port = htons(8080);

    // Bind the listening socket to the address and port
    if (bind(listen_sock, (struct sockaddr *)&listen_addr, sizeof(listen_addr)) < 0) {
        perror("Binding failed");
        exit(EXIT_FAILURE);
    }

    // Listen for incoming connections
    if (listen(listen_sock, MAX_CONNECTIONS) < 0) {
        perror("Listening failed");
        exit(EXIT_FAILURE);
    }

    printf("Listening for incoming connections...\n");

    while (1) {
        // Accept an incoming connection
        client_sock = accept(listen_sock, (struct sockaddr *)&client_addr, &client_len);
        if (client_sock < 0) {
            perror("Accept failed");
            exit(EXIT_FAILURE);
        }

        // Greet the client!
        printf("Hello, %s! Welcome to the happy firewall!\n", inet_ntoa(client_addr.sin_addr));

        // Read data from the client
        read(client_sock, buffer, 256);

        // Check if the client is saying "Happy Christmas"
        if (strstr(buffer, "Happy Christmas") != NULL) {
            // If the client is saying "Happy Christmas", print a happy message
            printf("Happy Christmas to you too, %s! May your network be merry and bright!\n", inet_ntoa(client_addr.sin_addr));

            // Send a happy message back to the client
            send(client_sock, "Happy Christmas to you too! 🎄🎅", 256, 0);
        } else {
            // If the client is not saying "Happy Christmas", block the connection
            printf("Blocked connection from %s. You naughty network, you!\n", inet_ntoa(client_addr.sin_addr));
            close(client_sock);
        }
    }

    return 0;
}