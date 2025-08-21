//Code Llama-13B DATASET v1.0 Category: TCP/IP Programming ; Style: scientific
// Program to demonstrate a unique C TCP/IP programming example
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <sys/select.h>

// Function to check if a number is prime
int is_prime(int num) {
    int i;
    for (i = 2; i <= num / 2; i++) {
        if (num % i == 0) {
            return 0;
        }
    }
    return 1;
}

// Function to calculate the nth prime number
int nth_prime(int n) {
    int num = 2;
    while (n > 0) {
        if (is_prime(num)) {
            n--;
        }
        num++;
    }
    return num - 1;
}

int main() {
    // Create a socket
    int sock = socket(AF_INET, SOCK_STREAM, 0);
    if (sock < 0) {
        perror("Error creating socket");
        exit(1);
    }

    // Set up the server address
    struct sockaddr_in server_addr;
    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(8080);
    server_addr.sin_addr.s_addr = INADDR_ANY;

    // Bind the socket to the address
    if (bind(sock, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
        perror("Error binding socket");
        exit(1);
    }

    // Listen for incoming connections
    if (listen(sock, 3) < 0) {
        perror("Error listening for connections");
        exit(1);
    }

    // Accept an incoming connection
    struct sockaddr_in client_addr;
    socklen_t client_len = sizeof(client_addr);
    int client_sock = accept(sock, (struct sockaddr *)&client_addr, &client_len);
    if (client_sock < 0) {
        perror("Error accepting connection");
        exit(1);
    }

    // Send a message to the client
    char message[256];
    sprintf(message, "Welcome to the prime number server! You are connected to the %dth prime number.", nth_prime(100));
    if (send(client_sock, message, strlen(message), 0) < 0) {
        perror("Error sending message");
        exit(1);
    }

    // Close the socket
    close(client_sock);

    return 0;
}