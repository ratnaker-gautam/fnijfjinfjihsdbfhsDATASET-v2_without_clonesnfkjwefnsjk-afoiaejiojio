//Code Llama-13B DATASET v1.0 Category: Client Server Application ; Style: innovative
// Client Server Application Example Program

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define PORT 8080
#define MAX_BUFFER_SIZE 1024

int main(int argc, char *argv[]) {
    int sock, new_sock, valread;
    struct sockaddr_in address;
    struct sockaddr_in client_address;
    int addrlen = sizeof(address);
    char buffer[MAX_BUFFER_SIZE];

    // Creating socket file descriptor
    if ((sock = socket(AF_INET, SOCK_STREAM, 0)) < 0) {
        perror("Socket creation failed");
        exit(EXIT_FAILURE);
    }

    // Filling server information
    address.sin_family = AF_INET;
    address.sin_addr.s_addr = INADDR_ANY;
    address.sin_port = htons(PORT);

    // Bind the socket with the server address
    if (bind(sock, (struct sockaddr *)&address, sizeof(address)) < 0) {
        perror("Bind failed");
        exit(EXIT_FAILURE);
    }

    // Listen to the client connection
    listen(sock, 3);

    while (1) {
        // Accept client connection
        if ((new_sock = accept(sock, (struct sockaddr *)&client_address, &addrlen)) < 0) {
            perror("Accept failed");
            exit(EXIT_FAILURE);
        }

        // Read client message
        valread = read(new_sock, buffer, MAX_BUFFER_SIZE);
        printf("%s\n", buffer);

        // Write server message
        char server_message[] = "Hello Client";
        write(new_sock, server_message, strlen(server_message));

        // Close client connection
        close(new_sock);
    }

    // Close server connection
    close(sock);

    return 0;
}