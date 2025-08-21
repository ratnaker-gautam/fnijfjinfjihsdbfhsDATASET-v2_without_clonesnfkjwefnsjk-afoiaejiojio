//LLAMA2-13B DATASET v1.0 Category: Networking ; Style: active
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define PORT 8080

int main() {
    int sock;
    struct sockaddr_in server, client;
    socklen_t client_len = sizeof(client);
    char buffer[256];

    // Create a socket
    sock = socket(AF_INET, SOCK_STREAM, 0);
    if (sock < 0) {
        perror("socket failed");
        exit(1);
    }

    // Set up the server address
    server.sin_family = AF_INET;
    server.sin_addr.s_addr = INADDR_ANY;
    server.sin_port = htons(PORT);

    // Bind the socket to the address and port
    if (bind(sock, (struct sockaddr *)&server, sizeof(server)) < 0) {
        perror("bind failed");
        exit(1);
    }

    // Listen for incoming connections
    if (listen(sock, 3) < 0) {
        perror("listen failed");
        exit(1);
    }

    printf("Listening for incoming connections...\n");

    // Accept an incoming connection
    client_len = sizeof(client);
    if ((sock = accept(sock, (struct sockaddr *)&client, &client_len)) < 0) {
        perror("accept failed");
        exit(1);
    }

    printf("Connection accepted from client IP address: %s and port %d\n",
           inet_ntoa(client.sin_addr), ntohs(client.sin_port));

    // Send a greeting message to the client
    send(sock, "Hello, client! Welcome to our creative networking example!\n", 256, 0);

    // Receive a message from the client and print it to the console
    recv(sock, buffer, 256, 0);
    printf("Client message: %s\n", buffer);

    // Send a response message to the client
    send(sock, "Thanks for connecting! We hope you enjoy our creative networking example!\n", 256, 0);

    // Close the socket
    close(sock);

    return 0;
}