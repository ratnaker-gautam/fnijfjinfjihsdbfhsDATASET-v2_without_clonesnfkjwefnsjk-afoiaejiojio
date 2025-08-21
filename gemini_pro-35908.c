//GEMINI-pro DATASET v1.0 Category: Networking ; Style: creative
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <unistd.h>

#define PORT 8080

int main(int argc, char** argv) {
    // Create a socket.
    int sock = socket(AF_INET, SOCK_STREAM, 0);
    if (sock < 0) {
        perror("socket");
        exit(1);
    }

    // Bind the socket to a local address and port.
    struct sockaddr_in addr;
    memset(&addr, 0, sizeof(addr));
    addr.sin_family = AF_INET;
    addr.sin_addr.s_addr = htonl(INADDR_ANY);
    addr.sin_port = htons(PORT);

    if (bind(sock, (struct sockaddr*)&addr, sizeof(addr)) < 0) {
        perror("bind");
        exit(1);
    }

    // Listen for incoming connections.
    if (listen(sock, 5) < 0) {
        perror("listen");
        exit(1);
    }

    // Accept an incoming connection.
    struct sockaddr_in client_addr;
    socklen_t client_addr_len = sizeof(client_addr);
    int client_sock = accept(sock, (struct sockaddr*)&client_addr, &client_addr_len);
    if (client_sock < 0) {
        perror("accept");
        exit(1);
    }

    // Print the client's IP address and port.
    char client_ip[INET_ADDRSTRLEN];
    inet_ntop(AF_INET, &client_addr.sin_addr, client_ip, INET_ADDRSTRLEN);
    printf("Client connected from %s:%d\n", client_ip, ntohs(client_addr.sin_port));

    // Receive data from the client.
    char buffer[1024];
    memset(buffer, 0, sizeof(buffer));
    int n = recv(client_sock, buffer, sizeof(buffer), 0);
    if (n < 0) {
        perror("recv");
        exit(1);
    }

    // Print the data received from the client.
    printf("Received %d bytes from client: %s\n", n, buffer);

    // Send data to the client.
    char response[] = "Hello from server!";
    if (send(client_sock, response, strlen(response), 0) < 0) {
        perror("send");
        exit(1);
    }

    // Close the client socket.
    close(client_sock);

    // Close the server socket.
    close(sock);

    return 0;
}