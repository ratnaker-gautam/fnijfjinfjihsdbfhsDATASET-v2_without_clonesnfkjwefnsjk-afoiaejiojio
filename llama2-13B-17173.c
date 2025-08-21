//LLAMA2-13B DATASET v1.0 Category: Socket programming ; Style: portable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define PORT 8080

int main(void) {
    int sock = socket(AF_INET, SOCK_STREAM, 0);
    struct sockaddr_in server_addr = {
        .sin_family = AF_INET,
        .sin_port = htons(PORT),
        .sin_addr.s_addr = INADDR_ANY
    };

    // Bind the socket to all available network interfaces
    bind(sock, (struct sockaddr *)&server_addr, sizeof(server_addr));

    // Listen for incoming connections
    listen(sock, 3);

    // Accept an incoming connection
    int client_sock = accept(sock, NULL, NULL);

    // Print the client IP address and port
    struct sockaddr_in client_addr;
    socklen_t client_len = sizeof(client_addr);
    getpeername(client_sock, (struct sockaddr *)&client_addr, &client_len);
    printf("Client IP: %s, Port: %d\n", inet_ntoa(client_addr.sin_addr), ntohs(client_addr.sin_port));

    // Send a welcome message to the client
    char message[] = "Hello, client!";
    send(client_sock, message, strlen(message), 0);

    // Receive a message from the client
    char buffer[1024];
    recv(client_sock, buffer, 1024, 0);
    printf("Client message: %s\n", buffer);

    // Send a response message to the client
    char* message2 = "Thank you for connecting!";
    send(client_sock, message2, strlen(message2), 0);

    // Close the socket
    close(client_sock);

    return 0;
}