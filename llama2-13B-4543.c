//LLAMA2-13B DATASET v1.0 Category: System administration ; Style: distributed
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define PORT 8080

int main(int argc, char *argv[]) {
    int sock_client, sock_server;
    struct sockaddr_in server_addr, client_addr;
    socklen_t client_len = sizeof(client_addr);
    char buffer[256];

    // Create the socket
    sock_client = socket(AF_INET, SOCK_STREAM, 0);
    if (sock_client < 0) {
        perror("socket creation failed");
        exit(EXIT_FAILURE);
    }

    // Set up the server address
    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(PORT);
    inet_pton(AF_INET, "127.0.0.1", &server_addr.sin_addr);

    // Connect to the server
    if (connect(sock_client, (struct sockaddr *)&server_addr, client_len) < 0) {
        perror("connect failed");
        exit(EXIT_FAILURE);
    }

    // Send a message to the server to initiate the file transfer
    send(sock_client, "INIT", 4, 0);

    // Receive the file request from the server
    recv(sock_client, buffer, 256, 0);

    // Print the file request
    printf("Received file request: %s\n", buffer);

    // Open the file on the client machine
    FILE *file = fopen(buffer, "r");
    if (file == NULL) {
        perror("file open failed");
        exit(EXIT_FAILURE);
    }

    // Send the file to the server
    while (fread(buffer, 1, 256, file) > 0) {
        send(sock_client, buffer, 256, 0);
    }

    // Close the file on the client machine
    fclose(file);

    // Send a message to the server to indicate the file transfer is complete
    send(sock_client, "DONE", 4, 0);

    // Close the socket
    close(sock_client);

    return 0;
}