//LLAMA2-13B DATASET v1.0 Category: Networking ; Style: systematic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define PORT 8080
#define BUFFER_SIZE 1024

int main(void)
{
    int sock = socket(AF_INET, SOCK_STREAM, 0);
    if (sock < 0)
    {
        perror("Socket creation failed");
        exit(EXIT_FAILURE);
    }

    struct sockaddr_in server_addr = {
        .sin_family = AF_INET,
        .sin_port = htons(PORT),
        .sin_addr.s_addr = inet_addr("127.0.0.1")
    };

    if (connect(sock, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0)
    {
        perror("Connection failed");
        exit(EXIT_FAILURE);
    }

    char buffer[BUFFER_SIZE];
    printf("Client: Connecting...\n");

    // Send a message to the server
    send(sock, "Hello, Server!", 13, 0);

    // Receive a message from the server
    recv(sock, buffer, BUFFER_SIZE, 0);
    printf("Client: Received message: %s\n", buffer);

    // Send another message to the server
    send(sock, "How are you?", 13, 0);

    // Receive another message from the server
    recv(sock, buffer, BUFFER_SIZE, 0);
    printf("Client: Received message: %s\n", buffer);

    // Close the connection
    close(sock);

    printf("Client: Disconnected\n");
    return 0;
}