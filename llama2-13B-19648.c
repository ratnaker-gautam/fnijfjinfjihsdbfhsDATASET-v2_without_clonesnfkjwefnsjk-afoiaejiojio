//LLAMA2-13B DATASET v1.0 Category: Email Client ; Style: optimized
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <arpa/inet.h>
#include <netinet/in.h>
#include <netdb.h>

#define BUFFER_SIZE 4096

typedef struct {
    char *host;
    int port;
} server_info_t;

typedef struct {
    char *message;
    size_t size;
} message_t;

int main(void) {
    int sock;
    struct sockaddr_in server_addr;
    char buffer[BUFFER_SIZE];
    message_t message;

    // Initialize the socket
    sock = socket(AF_INET, SOCK_STREAM, 0);
    if (sock < 0) {
        perror("socket failed");
        exit(EXIT_FAILURE);
    }

    // Set up the server address
    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(8025);
    inet_pton(AF_INET, "127.0.0.1", &server_addr.sin_addr);

    // Connect to the server
    if (connect(sock, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
        perror("connect failed");
        exit(EXIT_FAILURE);
    }

    // Send the message
    message.message = "Hello, server!";
    message.size = strlen(message.message);
    send(sock, message.message, message.size, 0);

    // Receive the response
    recv(sock, buffer, BUFFER_SIZE, 0);

    // Print the response
    printf("Received message: %s\n", buffer);

    // Close the socket
    close(sock);

    return 0;
}