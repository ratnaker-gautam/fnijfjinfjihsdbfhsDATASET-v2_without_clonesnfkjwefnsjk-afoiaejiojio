//LLAMA2-13B DATASET v1.0 Category: Port Scanner ; Style: detailed
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define PORT_RANGE 1024
#define MAX_CLIENTS 10

int main(int argc, char *argv[]) {
    int sock, port, i;
    struct sockaddr_in server, client;
    socklen_t client_len = sizeof(struct sockaddr_in);
    char buffer[256];

    // Create the socket
    sock = socket(AF_INET, SOCK_STREAM, 0);
    if (sock < 0) {
        perror("socket creation failed");
        exit(1);
    }

    // Set up the server address
    memset(&server, 0, sizeof(server));
    server.sin_family = AF_INET;
    server.sin_addr.s_addr = INADDR_ANY;
    server.sin_port = htons(8080);

    // Bind the socket to the address and port
    if (bind(sock, (struct sockaddr *)&server, sizeof(server)) < 0) {
        perror("bind failed");
        exit(1);
    }

    // Listen for incoming connections
    if (listen(sock, MAX_CLIENTS) < 0) {
        perror("listen failed");
        exit(1);
    }

    // Accept an incoming connection
    printf("Waiting for incoming connections...\n");
    for (i = 0; i < MAX_CLIENTS; i++) {
        if ((sock = accept(sock, (struct sockaddr *)&client, &client_len)) < 0) {
            perror("accept failed");
            continue;
        }

        // Print the client address and port
        printf("Connection from %s:%d\n",
               inet_ntoa(client.sin_addr), ntohs(client.sin_port));

        // Send a greeting message to the client
        send(sock, "Hello, client!", 13, 0);

        // Read data from the client and print it
        read(sock, buffer, 256);
        printf("Client message: %s\n", buffer);

        // Close the connection
        close(sock);
    }

    // Close the socket
    close(sock);

    return 0;
}