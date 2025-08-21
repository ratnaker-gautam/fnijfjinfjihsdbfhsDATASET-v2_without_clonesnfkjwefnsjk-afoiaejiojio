//LLAMA2-13B DATASET v1.0 Category: Email Client ; Style: random
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <unistd.h>
#include <sys/select.h>

#define MAX_MAILBOX_SIZE 1024
#define MAX_MESSAGE_SIZE 10240
#define PORT 8025

struct mailbox {
    char *message;
    size_t size;
};

int main(void) {
    int sock;
    struct sockaddr_in server_addr;
    struct mailbox mailbox;

    // Create a socket
    sock = socket(AF_INET, SOCK_STREAM, 0);
    if (sock < 0) {
        perror("socket() failed");
        exit(1);
    }

    // Set up the server address
    server_addr.sin_family = AF_INET;
    server_addr.sin_addr.s_addr = INADDR_ANY;
    server_addr.sin_port = htons(PORT);

    // Bind the socket to the address and port
    if (bind(sock, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
        perror("bind() failed");
        exit(1);
    }

    // Listen for incoming connections
    if (listen(sock, 3) < 0) {
        perror("listen() failed");
        exit(1);
    }

    printf("Waiting for incoming connections...\n");

    // Accept an incoming connection
    sock = accept(sock, NULL, NULL);
    if (sock < 0) {
        perror("accept() failed");
        exit(1);
    }

    printf("Connection accepted! Reading message...\n");

    // Read the message from the client
    char buffer[MAX_MESSAGE_SIZE];
    size_t bytes_read = read(sock, buffer, MAX_MESSAGE_SIZE);
    if (bytes_read < 0) {
        perror("read() failed");
        exit(1);
    }

    // Parse the message and store it in the mailbox
    mailbox.message = buffer;
    mailbox.size = bytes_read;

    // Send a response back to the client
    char *response = "Thank you for your message!";
    send(sock, response, strlen(response), 0);

    // Print the message
    printf("Received message: %s\n", mailbox.message);

    // Clean up and exit
    close(sock);
    return 0;
}