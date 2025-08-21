//LLAMA2-13B DATASET v1.0 Category: Firewall ; Style: calm
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <netinet/ip.h>
#include <arpa/inet.h>

#define PORT 8080

int main(void)
{
    int sock, client_sock;
    struct sockaddr_in server, client;
    socklen_t client_len = sizeof(client);
    char buffer[256];

    // Create a socket
    sock = socket(AF_INET, SOCK_STREAM, 0);
    if (sock < 0) {
        perror("socket failed");
        exit(EXIT_FAILURE);
    }

    // Set up the server socket
    server.sin_family = AF_INET;
    server.sin_addr.s_addr = INADDR_ANY;
    server.sin_port = htons(PORT);

    // Bind the socket to the port
    if (bind(sock, (struct sockaddr *)&server, sizeof(server)) < 0) {
        perror("bind failed");
        exit(EXIT_FAILURE);
    }

    // Listen for incoming connections
    if (listen(sock, 3) < 0) {
        perror("listen failed");
        exit(EXIT_FAILURE);
    }

    printf("Listening on port %d...\n", PORT);

    // Accept an incoming connection
    client_sock = accept(sock, (struct sockaddr *)&client, &client_len);
    if (client_sock < 0) {
        perror("accept failed");
        exit(EXIT_FAILURE);
    }

    printf("Connection accepted from %s:%d\n",
           inet_ntoa(client.sin_addr), ntohs(client.sin_port));

    // Read data from the client
    read(client_sock, buffer, 256);
    printf("Client message: %s\n", buffer);

    // Check if the client's message is "shutdown"
    if (strcmp(buffer, "shutdown") == 0) {
        printf("Shutting down...\n");
        close(client_sock);
        exit(EXIT_SUCCESS);
    }

    // Send a response back to the client
    char *response = "Hello, client!";
    send(client_sock, response, strlen(response), 0);

    // Close the socket
    close(client_sock);

    return EXIT_SUCCESS;
}