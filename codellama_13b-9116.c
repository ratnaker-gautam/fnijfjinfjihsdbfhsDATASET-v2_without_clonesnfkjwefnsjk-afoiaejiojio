//Code Llama-13B DATASET v1.0 Category: Networking ; Style: retro
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <arpa/inet.h>
#include <netinet/in.h>

#define PORT 8080

int main(int argc, char *argv[]) {
    struct sockaddr_in server_addr, client_addr;
    int sock, client_sock;
    socklen_t client_len = sizeof(client_addr);
    char client_ip[INET_ADDRSTRLEN];
    char message[1024];

    // Create a socket
    sock = socket(AF_INET, SOCK_STREAM, 0);
    if (sock < 0) {
        perror("socket() failed");
        return 1;
    }

    // Setup server address
    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(PORT);
    server_addr.sin_addr.s_addr = INADDR_ANY;
    memset(server_addr.sin_zero, '\0', sizeof(server_addr.sin_zero));

    // Bind the socket to the server address
    if (bind(sock, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
        perror("bind() failed");
        return 1;
    }

    // Listen for incoming connections
    if (listen(sock, 3) < 0) {
        perror("listen() failed");
        return 1;
    }

    printf("Server listening on port %d\n", PORT);

    while (1) {
        // Accept incoming connections
        client_sock = accept(sock, (struct sockaddr *)&client_addr, &client_len);
        if (client_sock < 0) {
            perror("accept() failed");
            return 1;
        }

        // Get the IP address of the client
        inet_ntop(AF_INET, &client_addr.sin_addr, client_ip, sizeof(client_ip));
        printf("Client connected: %s\n", client_ip);

        // Receive message from client
        if (recv(client_sock, message, 1024, 0) < 0) {
            perror("recv() failed");
            return 1;
        }

        // Print the received message
        printf("Message from client: %s\n", message);

        // Send a message to the client
        if (send(client_sock, "Hello, client!", 13, 0) < 0) {
            perror("send() failed");
            return 1;
        }

        // Close the connection
        close(client_sock);
    }

    return 0;
}