//LLAMA2-13B DATASET v1.0 Category: Networking ; Style: configurable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define PORT 8080
#define HOST "192.168.1.100"

int main(int argc, char *argv[]) {
    int sock;
    struct sockaddr_in server_addr;
    struct sockaddr_in client_addr;
    socklen_t client_len = sizeof(client_addr);
    char buffer[256];

    // Initialize the socket
    sock = socket(AF_INET, SOCK_STREAM, 0);
    if (sock < 0) {
        perror("Socket creation failed");
        exit(EXIT_FAILURE);
    }

    // Set the server address
    server_addr.sin_family = AF_INET;
    server_addr.sin_addr.s_addr = inet_addr(HOST);
    server_addr.sin_port = htons(PORT);

    // Connect to the server
    if (connect(sock, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
        perror("Connect failed");
        exit(EXIT_FAILURE);
    }

    // Read from the server
    read(sock, buffer, 256);
    printf("Received message from server: %s\n", buffer);

    // Print the client address
    getsockname(sock, (struct sockaddr *)&client_addr, &client_len);
    printf("Client address: %s\n", inet_ntoa(client_addr.sin_addr));

    // Write to the server
    strcpy(buffer, "Hello, server!");
    write(sock, buffer, strlen(buffer));

    // Close the socket
    close(sock);

    return 0;
}