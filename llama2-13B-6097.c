//LLAMA2-13B DATASET v1.0 Category: Networking ; Style: standalone
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define PORT 8080

int main(int argc, char *argv[]) {
    int sock, client_sock;
    struct sockaddr_in server_addr, client_addr;
    socklen_t client_len = sizeof(client_addr);
    char buffer[256];

    // Create a socket
    sock = socket(AF_INET, SOCK_STREAM, 0);
    if (sock < 0) {
        perror("Socket creation failed");
        exit(EXIT_FAILURE);
    }

    // Set up the server address
    server_addr.sin_family = AF_INET;
    server_addr.sin_addr.s_addr = inet_addr("127.0.0.1");
    server_addr.sin_port = htons(PORT);

    // Connect to the server
    if (connect(sock, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
        perror("Connection failed");
        exit(EXIT_FAILURE);
    }

    // Read from the server
    while (1) {
        // Receive a message from the server
        recv(sock, buffer, 256, 0);

        // Print the message
        printf("Server: %s\n", buffer);

        // Send a message back to the server
        send(sock, "Client: Hello!", 12, 0);
    }

    // Close the socket
    close(sock);

    return 0;
}

// Function to create a socket
int create_socket(int af, int type, int protocol) {
    int sock;
    sock = socket(af, type, protocol);
    if (sock < 0) {
        perror("Socket creation failed");
        exit(EXIT_FAILURE);
    }
    return sock;
}

// Function to send a message to the server
int send_message(int sock, char *message) {
    int sent = send(sock, message, strlen(message), 0);
    if (sent < 0) {
        perror("Message sending failed");
        exit(EXIT_FAILURE);
    }
    return sent;
}

// Function to receive a message from the server
int recv_message(int sock, char *buffer, int size) {
    int received = recv(sock, buffer, size, 0);
    if (received < 0) {
        perror("Message receiving failed");
        exit(EXIT_FAILURE);
    }
    return received;
}