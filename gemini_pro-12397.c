//GEMINI-pro DATASET v1.0 Category: Socket programming ; Style: realistic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <sys/types.h>
#include <netinet/in.h>

int main() {
    int server_sockfd, client_sockfd, portno;
    socklen_t client_len;
    struct sockaddr_in server_addr, client_addr;

    /* Create a server socket. */
    server_sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (server_sockfd < 0) {
        perror("ERROR opening socket");
        exit(1);
    }

    /* Set the server socket options. */
    memset((char *) &server_addr, 0, sizeof(server_addr));
    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(9999);
    server_addr.sin_addr.s_addr = INADDR_ANY;

    /* Bind the server socket to the specified address and port. */
    if (bind(server_sockfd, (struct sockaddr *) &server_addr, sizeof(server_addr)) < 0) {
        perror("ERROR on binding");
        exit(1);
    }

    /* Listen for incoming connections. */
    if (listen(server_sockfd, 5) < 0) {
        perror("ERROR on listen");
        exit(1);
    }

    /* Accept an incoming connection. */
    client_len = sizeof(client_addr);
    client_sockfd = accept(server_sockfd, (struct sockaddr *) &client_addr, &client_len);
    if (client_sockfd < 0) {
        perror("ERROR on accept");
        exit(1);
    }

    /* Send a message to the client. */
    char *message = "Hello from the server!\n";
    int sent_bytes = send(client_sockfd, message, strlen(message), 0);
    if (sent_bytes < 0) {
        perror("ERROR on send");
        exit(1);
    }

    /* Receive a message from the client. */
    char buffer[256];
    int received_bytes = recv(client_sockfd, buffer, sizeof(buffer), 0);
    if (received_bytes < 0) {
        perror("ERROR on recv");
        exit(1);
    }

    /* Print the received message. */
    printf("Received message from client: %s\n", buffer);

    /* Close the client socket. */
    close(client_sockfd);

    /* Close the server socket. */
    close(server_sockfd);

    return 0;
}