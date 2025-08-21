//LLAMA2-13B DATASET v1.0 Category: Port Scanner ; Style: introspective
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define PORT_RANGE 1024
#define MAX_CONNECTIONS 5

int main(int argc, char *argv[]) {
    int sock, port, conn_count = 0;
    struct sockaddr_in server_addr, client_addr;
    socklen_t client_len = sizeof(client_addr);
    char buffer[256];

    if (argc < 2) {
        printf("Usage: %s <target_ip>\n", argv[0]);
        return 1;
    }

    // Create a socket
    sock = socket(AF_INET, SOCK_STREAM, 0);
    if (sock < 0) {
        perror("socket creation failed");
        return 2;
    }

    // Set up the server address
    server_addr.sin_family = AF_INET;
    server_addr.sin_addr.s_addr = inet_addr(argv[1]);
    server_addr.sin_port = htons(8080);

    // Bind the socket to the address and port
    if (bind(sock, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
        perror("bind failed");
        return 3;
    }

    // Listen for incoming connections
    if (listen(sock, MAX_CONNECTIONS) < 0) {
        perror("listen failed");
        return 4;
    }

    printf("Listening for incoming connections...\n");

    // Accept and handle incoming connections
    while (1) {
        // Accept an incoming connection
        if ((conn_count < MAX_CONNECTIONS) && (accept(sock, (struct sockaddr *)&client_addr, &client_len) > 0)) {
            // Handle the incoming connection
            printf("Connection accepted from IP: %s, Port: %d\n", inet_ntoa(client_addr.sin_addr), ntohs(client_addr.sin_port));

            // Read data from the client
            read(sock, buffer, 256);
            printf("Client message: %s\n", buffer);

            // Send a response back to the client
            char *message = "Hello, client!";
            send(sock, message, strlen(message), 0);

            // Close the connection
            close(sock);
            conn_count++;
        }
    }

    return 0;
}