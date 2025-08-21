//Code Llama-13B DATASET v1.0 Category: TCP/IP Programming ; Style: portable
// A portable TCP/IP programming example program in C
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <unistd.h>
#include <errno.h>

// Define the port number and address
#define PORT 8080
#define ADDRESS "127.0.0.1"

// Define the message to be sent
char *message = "Hello, World!";

int main() {
    // Create a socket
    int sock = socket(AF_INET, SOCK_STREAM, 0);
    if (sock < 0) {
        perror("Error opening socket");
        exit(1);
    }

    // Define the address structure
    struct sockaddr_in address;
    address.sin_family = AF_INET;
    address.sin_port = htons(PORT);
    address.sin_addr.s_addr = inet_addr(ADDRESS);

    // Connect to the server
    if (connect(sock, (struct sockaddr *)&address, sizeof(address)) < 0) {
        perror("Error connecting to server");
        exit(1);
    }

    // Send the message to the server
    if (send(sock, message, strlen(message), 0) < 0) {
        perror("Error sending message to server");
        exit(1);
    }

    // Receive the response from the server
    char buffer[1024];
    int n = recv(sock, buffer, sizeof(buffer), 0);
    if (n < 0) {
        perror("Error receiving response from server");
        exit(1);
    }

    // Print the response
    printf("Response from server: %s\n", buffer);

    // Close the socket
    close(sock);

    return 0;
}