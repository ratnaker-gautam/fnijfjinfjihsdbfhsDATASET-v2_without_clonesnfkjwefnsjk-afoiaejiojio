//LLAMA2-13B DATASET v1.0 Category: Client Server Application ; Style: random
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define PORT 8080

int main(int argc, char *argv[]) {
    int sock, conn_sock;
    struct sockaddr_in server, client;
    socklen_t client_len = sizeof(struct sockaddr_in);
    char buffer[256];

    // Create the server socket
    sock = socket(AF_INET, SOCK_STREAM, 0);
    if (sock < 0) {
        perror("socket creation failed");
        exit(1);
    }

    // Set address and port number
    server.sin_family = AF_INET;
    server.sin_addr.s_addr = INADDR_ANY;
    server.sin_port = htons(PORT);

    // Bind the server socket
    if (bind(sock, (struct sockaddr *)&server, sizeof(server)) < 0) {
        perror("bind failed");
        exit(1);
    }

    // Listen for incoming connections
    if (listen(sock, 3) < 0) {
        perror("listen failed");
        exit(1);
    }

    printf("Server listening on port %d...\n", PORT);

    while (1) {
        // Accept an incoming connection
        conn_sock = accept(sock, (struct sockaddr *)&client, &client_len);
        if (conn_sock < 0) {
            perror("accept failed");
            exit(1);
        }

        // Receive data from the client
        read(conn_sock, buffer, 255);
        printf("Client message: %s\n", buffer);

        // Send a random message back to the client
        srand(time(NULL));
        char *message = "You said: ";
        strcat(message, buffer);
        strcat(message, "! Here's a random message back: ");
        strcat(message, "I love potatoes!");
        send(conn_sock, message, strlen(message), 0);

        // Close the connection
        close(conn_sock);
    }

    return 0;
}