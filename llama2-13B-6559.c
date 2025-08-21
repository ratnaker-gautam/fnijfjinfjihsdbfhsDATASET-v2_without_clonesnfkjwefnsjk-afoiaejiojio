//LLAMA2-13B DATASET v1.0 Category: Networking ; Style: medieval
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define MAX_CLIENT_LEN 100
#define MAX_MESSAGE_LEN 255

struct castle {
    int sock;
    char name[MAX_CLIENT_LEN];
};

int main() {
    int sock, client_sock;
    struct castle client;
    char message[MAX_MESSAGE_LEN];

    // Create a server socket
    sock = socket(AF_INET, SOCK_STREAM, 0);
    if (sock < 0) {
        perror("socket failed");
        exit(1);
    }

    // Set address and port number
    struct sockaddr_in server_addr = {
        .sin_family = AF_INET,
        .sin_port = htons(1234),
        .sin_addr.s_addr = INADDR_ANY
    };

    // Bind the server socket
    if (bind(sock, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
        perror("bind failed");
        exit(1);
    }

    // Listen for incoming connections
    if (listen(sock, 5) < 0) {
        perror("listen failed");
        exit(1);
    }

    printf("Server listening on port %d...\n", server_addr.sin_port);

    while (1) {
        // Accept an incoming connection
        client_sock = accept(sock, NULL, NULL);
        if (client_sock < 0) {
            perror("accept failed");
            exit(1);
        }

        // Receive message from client
        recv(client_sock, message, MAX_MESSAGE_LEN, 0);
        printf("Received message from client: %s\n", message);

        // Send response to client
        char *message2 = "Greetings, brave knight!";
        send(client_sock, message2, strlen(message2), 0);

        // Close the client socket
        close(client_sock);
    }

    return 0;
}