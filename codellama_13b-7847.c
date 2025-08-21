//Code Llama-13B DATASET v1.0 Category: Socket programming ; Style: shocked
// Socket programming example program

#include <stdio.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <unistd.h>
#include <string.h>

int main() {
    int sock;
    struct sockaddr_in serv_addr;
    struct sockaddr_in cli_addr;
    socklen_t cli_len = sizeof(cli_addr);
    char buffer[1024];

    // Create a socket
    sock = socket(AF_INET, SOCK_STREAM, 0);
    if (sock < 0) {
        perror("socket() failed");
        return 1;
    }

    // Initialize server address
    memset(&serv_addr, 0, sizeof(serv_addr));
    serv_addr.sin_family = AF_INET;
    serv_addr.sin_addr.s_addr = INADDR_ANY;
    serv_addr.sin_port = htons(8080);

    // Bind the socket to the server address
    if (bind(sock, (struct sockaddr*)&serv_addr, sizeof(serv_addr)) < 0) {
        perror("bind() failed");
        return 1;
    }

    // Listen for incoming connections
    if (listen(sock, 3) < 0) {
        perror("listen() failed");
        return 1;
    }

    // Accept incoming connections
    int new_sock = accept(sock, (struct sockaddr*)&cli_addr, &cli_len);
    if (new_sock < 0) {
        perror("accept() failed");
        return 1;
    }

    // Receive data from client
    recv(new_sock, buffer, sizeof(buffer), 0);
    printf("Received data: %s\n", buffer);

    // Send data to client
    send(new_sock, "Hello, client!", strlen("Hello, client!"), 0);

    // Close the socket
    close(new_sock);
    close(sock);

    return 0;
}