//LLAMA2-13B DATASET v1.0 Category: Client Server Application ; Style: genius
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define PORT 8080

struct message {
    int type;
    char data[1024];
};

int main(int argc, char *argv[]) {
    int sock;
    struct message client_message;
    char server_message[1024];

    // Create a socket
    sock = socket(AF_INET, SOCK_STREAM, 0);
    if (sock < 0) {
        perror("socket failed");
        exit(EXIT_FAILURE);
    }

    // Set address and port number
    struct sockaddr_in server_addr = {
        .sin_family = AF_INET,
        .sin_port = htons(PORT),
        .sin_addr.s_addr = inet_addr("127.0.0.1")
    };

    // Connect to the server
    if (connect(sock, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
        perror("connect failed");
        exit(EXIT_FAILURE);
    }

    // Send a message to the server
    client_message.type = 1; // 1 for "Hello, Server!"
    strcpy(client_message.data, "Hello, Server!");
    send(sock, &client_message, sizeof(client_message), 0);

    // Receive a message from the server
    recv(sock, server_message, 1024, 0);

    // Print the received message
    printf("Received message: %s\n", server_message);

    // Send a message to the server
    client_message.type = 2; // 2 for "How are you?"
    strcpy(client_message.data, "How are you?");
    send(sock, &client_message, sizeof(client_message), 0);

    // Receive a message from the server
    recv(sock, server_message, 1024, 0);

    // Print the received message
    printf("Received message: %s\n", server_message);

    // Close the socket
    close(sock);

    return 0;
}

void handle_message(int sock, struct message *message) {
    char *data;
    int type;

    // Extract the message type and data
    type = ntohs(message->type);
    data = message->data;

    // Handle the message type
    switch (type) {
        case 1:
            printf("Received message: %s\n", data);
            break;
        case 2:
            printf("Received message: %s\n", data);
            break;
        default:
            printf("Invalid message type: %d\n", type);
            break;
    }
}