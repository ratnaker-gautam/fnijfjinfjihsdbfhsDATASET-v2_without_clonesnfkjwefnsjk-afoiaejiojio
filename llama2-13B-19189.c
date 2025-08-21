//LLAMA2-13B DATASET v1.0 Category: Socket programming ; Style: excited
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <stdio.h>

int main() {
    int sock;
    struct sockaddr_in server, client;
    sock = socket(AF_INET, SOCK_STREAM, 0);
    if (sock < 0) {
        perror("Socket creation failed");
        exit(1);
    }

    // Set up the server address
    server.sin_family = AF_INET;
    server.sin_addr.s_addr = INADDR_ANY;
    server.sin_port = htons(8080);

    // Bind the socket to the address and port
    if (bind(sock, (struct sockaddr *)&server, sizeof(server)) < 0) {
        perror("Binding failed");
        exit(1);
    }

    // Listen for incoming connections
    if (listen(sock, 3) < 0) {
        perror("Listening failed");
        exit(1);
    }

    // Accept an incoming connection
    sock = accept(sock, (struct sockaddr *)&client, sizeof(client));
    if (sock < 0) {
        perror("Accept failed");
        exit(1);
    }

    // Send and receive data using the socket
    char buffer[1024];
    printf("Server: Hello, client!\n");
    send(sock, "Server: Hello, client!\n", strlen("Server: Hello, client!"), 0);
    recv(sock, buffer, 1024, 0);
    printf("Client: %s\n", buffer);

    // Close the socket
    close(sock);

    return 0;
}