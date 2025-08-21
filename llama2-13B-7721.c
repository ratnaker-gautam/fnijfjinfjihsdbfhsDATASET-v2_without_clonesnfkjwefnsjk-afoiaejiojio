//LLAMA2-13B DATASET v1.0 Category: Port Scanner ; Style: romantic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define PORT_START 22
#define PORT_END 1024

int main(void) {
    int sock, port;
    struct sockaddr_in server_addr;
    char buffer[256];

    // Initialize the socket
    sock = socket(AF_INET, SOCK_STREAM, 0);
    if (sock < 0) {
        perror("Socket creation failed");
        exit(1);
    }

    // Set up the server address
    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(PORT_START);
    inet_pton(AF_INET, "127.0.0.1", &server_addr.sin_addr);

    // Connect to the server
    if (connect(sock, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
        perror("Connect failed");
        exit(1);
    }

    // Send a romantic message
    strcpy(buffer, "My dearest port, I love you so much! 💕");
    send(sock, buffer, strlen(buffer), 0);

    // Listen for a response
    listen(sock, 5);

    // Accept a connection
    sock = accept(sock, NULL, NULL);

    // Send a second romantic message
    strcpy(buffer, "My love, your port is so beautiful and unique, just like you! 💗");
    send(sock, buffer, strlen(buffer), 0);

    // Close the connection
    close(sock);

    return 0;
}