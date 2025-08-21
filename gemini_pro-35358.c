//GEMINI-pro DATASET v1.0 Category: Client Server Application ; Style: future-proof
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define PORT 8080

int main(int argc, char const *argv[]) {
    // Create a socket for the client.
    int client_socket = socket(AF_INET, SOCK_STREAM, 0);
    if (client_socket < 0) {
        perror("socket");
        return EXIT_FAILURE;
    }

    // Create a server address.
    struct sockaddr_in server_address;
    memset(&server_address, 0, sizeof(server_address));
    server_address.sin_family = AF_INET;
    server_address.sin_port = htons(PORT);
    server_address.sin_addr.s_addr = inet_addr("127.0.0.1");

    // Connect to the server.
    if (connect(client_socket, (struct sockaddr *)&server_address, sizeof(server_address)) < 0) {
        perror("connect");
        return EXIT_FAILURE;
    }

    // Send a message to the server.
    char message[] = "Hello from the client!";
    if (send(client_socket, message, strlen(message), 0) < 0) {
        perror("send");
        return EXIT_FAILURE;
    }

    // Receive a message from the server.
    char buffer[1024] = {0};
    if (recv(client_socket, buffer, 1024, 0) < 0) {
        perror("recv");
        return EXIT_FAILURE;
    }

    // Print the message from the server.
    printf("Message from the server: %s\n", buffer);

    // Close the client socket.
    close(client_socket);

    return EXIT_SUCCESS;
}