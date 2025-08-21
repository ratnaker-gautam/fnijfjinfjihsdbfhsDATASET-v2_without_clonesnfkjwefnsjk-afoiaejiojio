//LLAMA2-13B DATASET v1.0 Category: Chat server ; Style: grateful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define PORT 8080

struct chat_message {
    char *message;
    int length;
};

int main(int argc, char *argv[]) {
    int sock, client_sock;
    sock = socket(AF_INET, SOCK_STREAM, 0);
    if (sock < 0) {
        perror("Socket creation failed");
        exit(EXIT_FAILURE);
    }

    // Set up server address
    struct sockaddr_in server_addr = {
        .sin_family = AF_INET,
        .sin_port = htons(PORT),
        .sin_addr.s_addr = INADDR_ANY
    };

    // Bind the socket to the address and port
    if (bind(sock, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
        perror("Binding failed");
        exit(EXIT_FAILURE);
    }

    // Listen for incoming connections
    if (listen(sock, 3) < 0) {
        perror("Listening failed");
        exit(EXIT_FAILURE);
    }

    printf("Server listening on port %d...\n", PORT);

    while (1) {
        // Accept incoming connection
        client_sock = accept(sock, NULL, NULL);
        if (client_sock < 0) {
            perror("Accept failed");
            continue;
        }

        // Read message from client
        char buffer[1024];
        int bytes_read = read(client_sock, buffer, 1024);
        if (bytes_read < 0) {
            perror("Read failed");
            close(client_sock);
            continue;
        }

        // Process message
        struct chat_message *message = (struct chat_message *)malloc(sizeof(struct chat_message));
        message->message = buffer;
        message->length = bytes_read;

        // Send message to all clients
        printf("Received message from client: %s\n", message->message);
        broadcast(message, client_sock);

        // Free message memory
        free(message);
    }

    return 0;
}

void broadcast(struct chat_message *message, int sock) {
    // Loop through all clients and send message
    struct sockaddr_in client_addr;
    socklen_t client_len = sizeof(client_addr);
    int i = 0;

    // Get list of all clients
    struct sockaddr_in *clients = malloc(sizeof(struct sockaddr_in) * 10);
    getsockname(sock, (struct sockaddr *)&client_addr, &client_len);
    printf("Broadcasting message to %d clients...\n", client_len);

    for (int j = 0; j < client_len; j++) {
        // Send message to client
        if (sendto(sock, message->message, message->length, 0, (struct sockaddr *)&clients[i], client_len) < 0) {
            perror("Sending message failed");
            break;
        }
        i++;
    }

    // Free client list memory
    free(clients);
}