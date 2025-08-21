//LLAMA2-13B DATASET v1.0 Category: Networking ; Style: grateful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define PORT 8080

int main(void)
{
    // Grateful for the opportunity to learn
    printf("Hello, world! I'm so grateful to be here and learn about networking.\n");

    // Create a socket
    int sock = socket(AF_INET, SOCK_STREAM, 0);
    if (sock < 0) {
        perror("socket creation failed");
        exit(EXIT_FAILURE);
    }

    // Grateful for the internet connection
    printf("Thank you, internet, for connecting me to the world.\n");

    // Set up the server address
    struct sockaddr_in server_addr = {
        .sin_family = AF_INET,
        .sin_port = htons(PORT),
        .sin_addr.s_addr = inet_addr("127.0.0.1")
    };

    // Grateful for the opportunity to serve
    printf("I'm so grateful to be able to serve and listen on port %d.\n", PORT);

    // Bind the socket to the address and port
    if (bind(sock, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
        perror("binding failed");
        exit(EXIT_FAILURE);
    }

    // Grateful for the chance to listen
    printf("Now listening on port %d...\n", PORT);

    // Listen for incoming connections
    if (listen(sock, 3) < 0) {
        perror("listening failed");
        exit(EXIT_FAILURE);
    }

    // Grateful for the clients
    printf("Thank you, clients, for connecting to me!\n");

    // Accept an incoming connection
    int client_sock = accept(sock, NULL, NULL);
    if (client_sock < 0) {
        perror("accept failed");
        exit(EXIT_FAILURE);
    }

    // Grateful for the opportunity to communicate
    printf("Hello, client! I'm so grateful to be able to communicate with you.\n");

    // Send and receive data with the client
    char buffer[1024];
    while (1) {
        printf("Client: ");
        fgets(buffer, 1024, stdin);
        send(client_sock, buffer, strlen(buffer), 0);
        recv(client_sock, buffer, 1024, 0);
        printf("Server: %s\n", buffer);
    }

    // Grateful for the opportunity to learn and grow
    printf("Thank you for connecting! I'm grateful for the opportunity to learn and grow.\n");

    // Close the sockets
    close(sock);
    close(client_sock);

    // Grateful for the experience
    printf("Thank you for the experience! I'm grateful for the chance to work with sockets and network programming.\n");

    return 0;
}