//LLAMA2-13B DATASET v1.0 Category: Bitwise operations ; Style: distributed
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define PORT 8080

int main(int argc, char *argv[]) {
    int sock, client_sock;
    struct sockaddr_in server, client;
    socklen_t client_len = sizeof(client);
    char buffer[256];

    // Create the server socket
    sock = socket(AF_INET, SOCK_STREAM, 0);
    if (sock < 0) {
        perror("socket creation failed");
        exit(1);
    }

    // Set up the server address
    memset(&server, 0, sizeof(server));
    server.sin_family = AF_INET;
    server.sin_addr.s_addr = INADDR_ANY;
    server.sin_port = htons(PORT);

    // Bind the server socket to the address and port
    if (bind(sock, (struct sockaddr *)&server, sizeof(server)) < 0) {
        perror("bind failed");
        exit(1);
    }

    // Listen for incoming connections
    if (listen(sock, 3) < 0) {
        perror("listen failed");
        exit(1);
    }

    printf("Server listening on port %d...\n", PORT);

    while (1) {
        // Accept an incoming connection
        client_sock = accept(sock, (struct sockaddr *)&client, &client_len);
        if (client_sock < 0) {
            perror("accept failed");
            exit(1);
        }

        // Read data from the client
        read(client_sock, buffer, 256);

        // Perform bitwise operations on the received data
        uint32_t data = ntohl(*((uint32_t *)buffer));
        data = data >> 1; // Shift the data right by one bit
        data = data | (data << 31); // Set the 31st bit to 1
        data = data & ~(data >> 2); // Clear the least significant two bits

        // Send the modified data back to the client
        send(client_sock, (void *)&data, sizeof(data), 0);

        // Close the client socket
        close(client_sock);
    }

    return 0;
}