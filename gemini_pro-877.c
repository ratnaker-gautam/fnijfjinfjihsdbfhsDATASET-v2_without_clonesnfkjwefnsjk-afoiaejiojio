//GEMINI-pro DATASET v1.0 Category: TCP/IP Programming ; Style: Romeo and Juliet
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <arpa/inet.h>
#include <unistd.h>

// Define the ports used by Romeo and Juliet
#define ROMEO_PORT 5000
#define JULIET_PORT 5001

// Define the Romeo's and Juliet's IP addresses
#define ROMEO_IP_ADDRESS "127.0.0.1"
#define JULIET_IP_ADDRESS "127.0.0.2"

// Define the maximum length of a message
#define MAX_MESSAGE_LENGTH 1024

int main(int argc, char **argv) {
    // Create a TCP socket for Romeo
    int romeo_socket = socket(AF_INET, SOCK_STREAM, 0);
    if (romeo_socket == -1) {
        perror("Romeo: Could not create socket");
        exit(1);
    }

    // Create a TCP socket for Juliet
    int juliet_socket = socket(AF_INET, SOCK_STREAM, 0);
    if (juliet_socket == -1) {
        perror("Juliet: Could not create socket");
        exit(1);
    }

    // Bind Romeo's socket to the Romeo port
    struct sockaddr_in romeo_address;
    memset(&romeo_address, 0, sizeof(romeo_address));
    romeo_address.sin_family = AF_INET;
    romeo_address.sin_port = htons(ROMEO_PORT);
    romeo_address.sin_addr.s_addr = inet_addr(ROMEO_IP_ADDRESS);
    if (bind(romeo_socket, (struct sockaddr *) &romeo_address, sizeof(romeo_address)) == -1) {
        perror("Romeo: Could not bind socket to port");
        exit(1);
    }

    // Bind Juliet's socket to the Juliet port
    struct sockaddr_in juliet_address;
    memset(&juliet_address, 0, sizeof(juliet_address));
    juliet_address.sin_family = AF_INET;
    juliet_address.sin_port = htons(JULIET_PORT);
    juliet_address.sin_addr.s_addr = inet_addr(JULIET_IP_ADDRESS);
    if (bind(juliet_socket, (struct sockaddr *) &juliet_address, sizeof(juliet_address)) == -1) {
        perror("Juliet: Could not bind socket to port");
        exit(1);
    }

    // Listen for connections on Romeo's socket
    if (listen(romeo_socket, 1) == -1) {
        perror("Romeo: Could not listen for connections");
        exit(1);
    }

    // Listen for connections on Juliet's socket
    if (listen(juliet_socket, 1) == -1) {
        perror("Juliet: Could not listen for connections");
        exit(1);
    }

    // Romeo and Juliet wait for each other to connect
    printf("Romeo and Juliet are waiting for each other to connect...\n");
    int romeo_client_socket, juliet_client_socket;
    struct sockaddr_in romeo_client_address, juliet_client_address;
    socklen_t romeo_client_address_length = sizeof(romeo_client_address), juliet_client_address_length = sizeof(juliet_client_address);
    while (1) {
        romeo_client_socket = accept(romeo_socket, (struct sockaddr *) &romeo_client_address, &romeo_client_address_length);
        if (romeo_client_socket == -1) {
            perror("Romeo: Could not accept connection");
            continue;
        }

        juliet_client_socket = accept(juliet_socket, (struct sockaddr *) &juliet_client_address, &juliet_client_address_length);
        if (juliet_client_socket == -1) {
            perror("Juliet: Could not accept connection");
            continue;
        }

        printf("Romeo and Juliet are now connected!\n");
        break;
    }

    // Romeo and Juliet exchange messages
    char message[MAX_MESSAGE_LENGTH];
    while (1) {
        // Romeo sends a message to Juliet
        printf("Romeo: ");
        fgets(message, MAX_MESSAGE_LENGTH, stdin);
        if (send(romeo_client_socket, message, strlen(message), 0) == -1) {
            perror("Romeo: Could not send message to Juliet");
            break;
        }

        // Juliet sends a message to Romeo
        printf("Juliet: ");
        fgets(message, MAX_MESSAGE_LENGTH, stdin);
        if (send(juliet_client_socket, message, strlen(message), 0) == -1) {
            perror("Juliet: Could not send message to Romeo");
            break;
        }
    }

    // Romeo and Juliet close their connections
    close(romeo_client_socket);
    close(juliet_client_socket);
    close(romeo_socket);
    close(juliet_socket);

    return 0;
}