//GEMINI-pro DATASET v1.0 Category: Networking ; Style: puzzling
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <unistd.h>

// A macro that makes our lives easier
#define ERROR(fmt, args...) { fprintf(stderr, fmt "\n", ##args); exit(EXIT_FAILURE); }

int main() {
    // A socket is a file descriptor that represents a network endpoint
    int server_socket;
    if ((server_socket = socket(AF_INET, SOCK_STREAM, 0)) == -1) {
        ERROR("Error opening a socket");
    }

    struct sockaddr_in server_address;
    server_address.sin_family = AF_INET;
    server_address.sin_port = htons(50505);
    server_address.sin_addr.s_addr = inet_addr("127.0.0.1");
    if (bind(server_socket, (struct sockaddr *)&server_address, sizeof(server_address)) == -1) {
        ERROR("Error binding the socket to an address");
    }

    if (listen(server_socket, 5) == -1) {
        ERROR("Error listening on the socket");
    }

    struct sockaddr_in client_address;
    socklen_t client_address_size = sizeof(client_address);
    int client_socket;
    while ((client_socket = accept(server_socket, (struct sockaddr *)&client_address, &client_address_size)) != -1) {
        char buffer[1024];
        if (recv(client_socket, buffer, sizeof(buffer), 0) == -1) {
            close(client_socket);
            ERROR("Error receiving data from the client");
        }
        
        // The client sent a message, let's process it
        printf("Received message: %s", buffer);

        // Now we send a response back to the client
        char response[1024];
        sprintf(response, "Received your message: %s", buffer);
        if (send(client_socket, response, strlen(response), 0) == -1) {
            close(client_socket);
            ERROR("Error sending response to the client");
        }

        close(client_socket);
    }

    close(server_socket);
    return EXIT_SUCCESS;
}