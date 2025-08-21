//LLAMA2-13B DATASET v1.0 Category: Client Server Application ; Style: accurate
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define PORT 8080

int main() {
    int sock = socket(AF_INET, SOCK_STREAM, 0);
    struct sockaddr_in server_addr = {
        .sin_family = AF_INET,
        .sin_port = htons(PORT),
        .sin_addr.s_addr = inet_addr("127.0.0.1")
    };
    connect(sock, (struct sockaddr *)&server_addr, sizeof(server_addr));

    char buffer[1024];
    printf("Client: Connecting to server...\n");
    send(sock, "Hello, server!", 13, 0);

    // Receive response from server
    recv(sock, buffer, 1024, 0);
    printf("Client: Received message from server: %s\n", buffer);

    // Send another message to server
    send(sock, "How are you today?", 14, 0);

    // Receive another message from server
    recv(sock, buffer, 1024, 0);
    printf("Client: Received message from server: %s\n", buffer);

    close(sock);
    return 0;
}

int server() {
    int sock = socket(AF_INET, SOCK_STREAM, 0);
    struct sockaddr_in client_addr = {
        .sin_family = AF_INET,
        .sin_port = htons(PORT),
        .sin_addr.s_addr = inet_addr("127.0.0.1")
    };
    bind(sock, (struct sockaddr *)&client_addr, sizeof(client_addr));
    listen(sock, 3);

    printf("Server: Listening for incoming connections...\n");

    int client_sock = accept(sock, NULL, NULL);
    char buffer[1024];

    printf("Server: Connection accepted from client IP: %s\n",
           inet_ntoa(client_addr.sin_addr));

    // Receive message from client
    recv(client_sock, buffer, 1024, 0);
    printf("Server: Received message from client: %s\n", buffer);

    // Send response to client
    char *message = "Hello, client!";
    send(client_sock, message, strlen(message), 0);

    // Receive another message from client
    recv(client_sock, buffer, 1024, 0);
    printf("Server: Received message from client: %s\n", buffer);

    close(client_sock);
    return 0;
}