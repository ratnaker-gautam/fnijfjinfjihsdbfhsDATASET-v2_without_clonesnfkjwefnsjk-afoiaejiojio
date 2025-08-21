//LLAMA2-13B DATASET v1.0 Category: Client Server Application ; Style: genius
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <unistd.h>

#define PORT 8080

struct message {
    char *data;
    int length;
};

int main() {
    int sock, client_sock;
    struct message message;
    char buffer[1024];

    // Create the server socket
    sock = socket(AF_INET, SOCK_STREAM, 0);
    if (sock < 0) {
        perror("socket failed");
        exit(1);
    }

    // Set address and port number
    struct sockaddr_in server_addr = {
        .sin_family = AF_INET,
        .sin_addr.s_addr = INADDR_ANY,
        .sin_port = htons(PORT)
    };

    // Bind the server socket to the address and port
    if (bind(sock, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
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
        client_sock = accept(sock, NULL, NULL);
        if (client_sock < 0) {
            perror("accept failed");
            exit(1);
        }

        // Read data from the client
        read(client_sock, buffer, 1024);
        message.data = buffer;
        message.length = strlen(buffer);

        // Process the message
        if (message.length > 0) {
            printf("Received message from client: %s\n", message.data);

            // Send a response back to the client
            char *response = "Hello, client!";
            send(client_sock, response, strlen(response), 0);
        }

        // Close the client socket
        close(client_sock);
    }

    return 0;
}