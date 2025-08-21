//Code Llama-13B DATASET v1.0 Category: Networking ; Style: romantic
/*
 * A romantic networking program in C
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <arpa/inet.h>
#include <unistd.h>

#define MAX_BUF_LEN 1024

int main(int argc, char *argv[]) {
    int sock_fd, n;
    struct sockaddr_in server_addr, client_addr;
    socklen_t client_len = sizeof(client_addr);
    char buffer[MAX_BUF_LEN];

    // create a socket
    sock_fd = socket(AF_INET, SOCK_STREAM, 0);
    if (sock_fd < 0) {
        perror("Error creating socket");
        exit(1);
    }

    // set up the server address
    memset(&server_addr, 0, sizeof(server_addr));
    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(8080);
    server_addr.sin_addr.s_addr = htonl(INADDR_ANY);

    // bind the socket to the server address
    if (bind(sock_fd, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
        perror("Error binding socket");
        exit(1);
    }

    // listen for incoming connections
    if (listen(sock_fd, 3) < 0) {
        perror("Error listening on socket");
        exit(1);
    }

    printf("Server waiting for incoming connections...\n");

    // accept an incoming connection
    int client_fd = accept(sock_fd, (struct sockaddr *)&client_addr, &client_len);
    if (client_fd < 0) {
        perror("Error accepting connection");
        exit(1);
    }

    printf("Connection accepted from %s\n", inet_ntoa(client_addr.sin_addr));

    // read data from the client
    while ((n = read(client_fd, buffer, MAX_BUF_LEN)) > 0) {
        printf("Received %d bytes from client\n", n);
        printf("Data: %s\n", buffer);
    }

    if (n < 0) {
        perror("Error reading from socket");
        exit(1);
    }

    // write data to the client
    char response[] = "Thank you for connecting to me!";
    n = write(client_fd, response, strlen(response));
    if (n < 0) {
        perror("Error writing to socket");
        exit(1);
    }

    printf("Sent %d bytes to client\n", n);

    // close the client connection
    close(client_fd);

    return 0;
}