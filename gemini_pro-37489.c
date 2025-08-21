//GEMINI-pro DATASET v1.0 Category: TCP/IP Programming ; Style: single-threaded
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/socket.h>
#include <netinet/in.h>

int main() {
    // Create a socket
    int sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd == -1) {
        perror("socket");
        return EXIT_FAILURE;
    }

    // Bind the socket to an address
    struct sockaddr_in addr;
    memset(&addr, 0, sizeof(addr));
    addr.sin_family = AF_INET;
    addr.sin_port = htons(8080);
    addr.sin_addr.s_addr = htonl(INADDR_ANY);
    int bind_status = bind(sockfd, (struct sockaddr *) &addr, sizeof(addr));
    if (bind_status == -1) {
        perror("bind");
        return EXIT_FAILURE;
    }

    // Listen for connections
    int listen_status = listen(sockfd, 5);
    if (listen_status == -1) {
        perror("listen");
        return EXIT_FAILURE;
    }

    // Accept a connection
    struct sockaddr_in client_addr;
    socklen_t client_addr_len = sizeof(client_addr);
    int client_sockfd = accept(sockfd, (struct sockaddr *) &client_addr, &client_addr_len);
    if (client_sockfd == -1) {
        perror("accept");
        return EXIT_FAILURE;
    }

    // Receive data from the client
    char buffer[1024];
    memset(buffer, 0, sizeof(buffer));
    int recv_status = recv(client_sockfd, buffer, sizeof(buffer), 0);
    if (recv_status == -1) {
        perror("recv");
        return EXIT_FAILURE;
    }

    // Print the data to the console
    printf("Received data from client: %s\n", buffer);

    // Send data to the client
    const char *response = "HTTP/1.1 200 OK\nContent-Type: text/html\n\n<h1>Hello, world!</h1>";
    int send_status = send(client_sockfd, response, strlen(response), 0);
    if (send_status == -1) {
        perror("send");
        return EXIT_FAILURE;
    }

    // Close the client socket
    close(client_sockfd);

    // Close the server socket
    close(sockfd);

    return EXIT_SUCCESS;
}