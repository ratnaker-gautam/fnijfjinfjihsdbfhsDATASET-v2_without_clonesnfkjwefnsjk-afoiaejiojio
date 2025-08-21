//LLAMA2-13B DATASET v1.0 Category: Socket programming ; Style: systematic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define PORT 8080

int main(int argc, char *argv[]) {
    int sock, len;
    struct sockaddr_in server_addr;
    char message[256];

    // Create a socket
    sock = socket(AF_INET, SOCK_STREAM, 0);
    if (sock < 0) {
        perror("socket creation failed");
        exit(1);
    }

    // Set address and port number
    server_addr.sin_family = AF_INET;
    server_addr.sin_addr.s_addr = inet_addr("127.0.0.1"); // Replace with your server IP
    server_addr.sin_port = htons(PORT);

    // Connect to the server
    if (connect(sock, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
        perror("connect failed");
        exit(1);
    }

    // Send message to the server
    printf("Enter a message: ");
    fgets(message, 256, stdin);
    send(sock, message, strlen(message), 0);

    // Receive message from the server
    len = recv(sock, message, 256, 0);
    if (len < 0) {
        perror("receive failed");
        exit(1);
    }

    // Print the received message
    printf("Received message: %s\n", message);

    // Close the socket
    close(sock);

    return 0;
}