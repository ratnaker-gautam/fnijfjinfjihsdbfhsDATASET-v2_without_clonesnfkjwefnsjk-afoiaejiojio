//Code Llama-13B DATASET v1.0 Category: Network Quality of Service (QoS) monitor ; Style: irregular
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <errno.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define PORT 80
#define BUF_SIZE 1024

int main(int argc, char *argv[]) {
    int sock, new_sock, valread;
    struct sockaddr_in address;
    struct sockaddr_in client_address;
    int addrlen = sizeof(address);
    char buffer[BUF_SIZE];

    // Create a socket
    if ((sock = socket(AF_INET, SOCK_STREAM, 0)) < 0) {
        perror("Socket creation failed");
        exit(EXIT_FAILURE);
    }

    // Bind the socket
    address.sin_family = AF_INET;
    address.sin_addr.s_addr = INADDR_ANY;
    address.sin_port = htons(PORT);
    if (bind(sock, (struct sockaddr *)&address, addrlen) < 0) {
        perror("Binding failed");
        exit(EXIT_FAILURE);
    }

    // Listen for incoming connections
    if (listen(sock, 3) < 0) {
        perror("Listening failed");
        exit(EXIT_FAILURE);
    }

    // Accept incoming connections
    while (1) {
        if ((new_sock = accept(sock, (struct sockaddr *)&client_address, &addrlen)) < 0) {
            perror("Accepting failed");
            exit(EXIT_FAILURE);
        }

        // Get the client's IP address and port number
        printf("Client IP address is: %s\n", inet_ntoa(client_address.sin_addr));
        printf("Client port number is: %d\n", ntohs(client_address.sin_port));

        // Receive and print the client's message
        valread = read(new_sock, buffer, BUF_SIZE);
        printf("Client message: %s\n", buffer);

        // Send a response to the client
        char *message = "Hello, client!";
        write(new_sock, message, strlen(message));

        // Close the socket
        close(new_sock);
    }

    // Close the socket
    close(sock);
    return 0;
}