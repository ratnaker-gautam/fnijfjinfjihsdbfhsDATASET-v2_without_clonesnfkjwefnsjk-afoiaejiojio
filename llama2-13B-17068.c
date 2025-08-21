//LLAMA2-13B DATASET v1.0 Category: Spell checking ; Style: distributed
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define PORT 8080

int main() {
    int sock, conn_sock;
    struct sockaddr_in server_addr, client_addr;
    socklen_t client_len = sizeof(client_addr);
    char buffer[256];

    // Create a socket
    sock = socket(AF_INET, SOCK_STREAM, 0);
    if (sock < 0) {
        perror("socket creation failed");
        exit(EXIT_FAILURE);
    }

    // Set up the server address
    server_addr.sin_family = AF_INET;
    server_addr.sin_addr.s_addr = INADDR_ANY;
    server_addr.sin_port = htons(PORT);

    // Bind the socket to the address and port
    if (bind(sock, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
        perror("bind failed");
        exit(EXIT_FAILURE);
    }

    // Listen for incoming connections
    if (listen(sock, 3) < 0) {
        perror("listen failed");
        exit(EXIT_FAILURE);
    }

    printf("Server listening on port %d...\n", PORT);

    while (1) {
        // Accept an incoming connection
        conn_sock = accept(sock, (struct sockaddr *)&client_addr, &client_len);
        if (conn_sock < 0) {
            perror("accept failed");
            exit(EXIT_FAILURE);
        }

        // Read the message from the client
        read(conn_sock, buffer, 256);

        // Check the message for spelling errors
        if (strstr(buffer, "spell") != NULL) {
            // Send a response back to the client
            char *message = "Spelling error detected!";
            send(conn_sock, message, strlen(message), 0);
        } else {
            // Send a response back to the client indicating that the message is correct
            char *message = "Message received and processed successfully!";
            send(conn_sock, message, strlen(message), 0);
        }

        // Close the connection
        close(conn_sock);
    }

    return 0;
}