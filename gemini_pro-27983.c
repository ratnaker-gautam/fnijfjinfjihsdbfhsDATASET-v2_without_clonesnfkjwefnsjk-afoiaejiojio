//GEMINI-pro DATASET v1.0 Category: Socket programming ; Style: detailed
#include <stdio.h>
#include <unistd.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <string.h>

int main()
{
    // Create a socket.
    int sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd == -1) {
        perror("socket");
        return 1;
    }

    // Set the socket options.
    int optval = 1;
    if (setsockopt(sockfd, SOL_SOCKET, SO_REUSEADDR, &optval, sizeof(optval)) == -1) {
        perror("setsockopt");
        return 1;
    }

    // Bind the socket to an address.
    struct sockaddr_in addr;
    memset(&addr, 0, sizeof(addr));
    addr.sin_family = AF_INET;
    addr.sin_addr.s_addr = htonl(INADDR_ANY);
    addr.sin_port = htons(8080);
    if (bind(sockfd, (struct sockaddr *)&addr, sizeof(addr)) == -1) {
        perror("bind");
        return 1;
    }

    // Listen for connections.
    if (listen(sockfd, 5) == -1) {
        perror("listen");
        return 1;
    }

    // Accept a connection.
    struct sockaddr_in client_addr;
    socklen_t client_addr_len = sizeof(client_addr);
    int client_sockfd = accept(sockfd, (struct sockaddr *)&client_addr, &client_addr_len);
    if (client_sockfd == -1) {
        perror("accept");
        return 1;
    }

    // Read data from the client.
    char buffer[1024];
    memset(buffer, 0, sizeof(buffer));
    int bytes_read = read(client_sockfd, buffer, sizeof(buffer));
    if (bytes_read == -1) {
        perror("read");
        return 1;
    }

    // Print the data to the console.
    printf("Received data: %s\n", buffer);

    // Write data to the client.
    const char *response = "HTTP/1.1 200 OK\nContent-Length: 12\n\nHello world!\n";
    if (write(client_sockfd, response, strlen(response)) == -1) {
        perror("write");
        return 1;
    }

    // Close the client socket.
    if (close(client_sockfd) == -1) {
        perror("close");
        return 1;
    }

    // Close the server socket.
    if (close(sockfd) == -1) {
        perror("close");
        return 1;
    }

    return 0;
}