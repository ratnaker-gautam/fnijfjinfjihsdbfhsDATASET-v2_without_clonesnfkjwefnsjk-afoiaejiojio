//LLAMA2-13B DATASET v1.0 Category: Networking ; Style: accurate
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define PORT 8080

int main(int argc, char *argv[]) {
    int sock;
    struct sockaddr_in server, client;
    socklen_t clntlen = sizeof(client);
    char buffer[256];

    // Create a socket
    sock = socket(AF_INET, SOCK_STREAM, 0);
    if (sock < 0) {
        perror("socket creation failed");
        exit(1);
    }

    // Set address and port number of the server
    server.sin_family = AF_INET;
    server.sin_addr.s_addr = INADDR_ANY;
    server.sin_port = htons(PORT);

    // Bind the socket to the address and port
    if (bind(sock, (struct sockaddr *)&server, sizeof(server)) < 0) {
        perror("binding failed");
        exit(1);
    }

    // Listen for incoming connections
    if (listen(sock, 3) < 0) {
        perror("listening failed");
        exit(1);
    }

    printf("Listening for incoming connections...\n");

    // Accept an incoming connection
    if ((clntlen = accept(sock, (struct sockaddr *)&client, (socklen_t*)&clntlen)) < 0) {
        perror("accept failed");
        exit(1);
    }

    printf("Connection accepted from client IP address: %s and port %d\n",
           inet_ntoa(client.sin_addr), ntohs(client.sin_port));

    // Send and receive data using the socket
    while (1) {
        // Send data to the client
        send(sock, "Hello, client!", 13, 0);

        // Receive data from the client
        recv(sock, buffer, 256, 0);

        // Print the received data
        printf("Received message from client: %s\n", buffer);
    }

    // Close the socket
    close(sock);

    return 0;
}