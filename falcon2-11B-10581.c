//Falcon2-11B DATASET v1.0 Category: Simple Web Server ; Style: peaceful
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <string.h>

#define PORT 8080

/* Handle incoming connections */
void handle_connection(int sockfd) {
    char buffer[1024];

    /* Receive data from client */
    recv(sockfd, buffer, sizeof(buffer), 0);

    /* Print received data */
    printf("Received: %s\n", buffer);

    /* Send response message */
    send(sockfd, "Hello, world!", sizeof("Hello, world!"), 0);

    /* Close the connection */
    close(sockfd);
}

int main(int argc, char *argv[]) {
    int server_fd, new_socket, len;
    struct sockaddr_in server, client;
    char buffer[1024];

    /* Create the server socket */
    if ((server_fd = socket(AF_INET, SOCK_STREAM, 0)) == -1) {
        perror("socket");
        exit(1);
    }

    /* Set up the server address */
    server.sin_family = AF_INET;
    server.sin_addr.s_addr = INADDR_ANY;
    server.sin_port = htons(PORT);

    /* Bind the socket to the address */
    if (bind(server_fd, (struct sockaddr *)&server, sizeof(server)) == -1) {
        perror("bind");
        exit(1);
    }

    /* Start listening for incoming connections */
    if (listen(server_fd, 5) == -1) {
        perror("listen");
        exit(1);
    }

    while (1) {
        /* Accept the incoming connection */
        if ((new_socket = accept(server_fd, (struct sockaddr *)&client, (socklen_t*)&len)) == -1) {
            perror("accept");
            exit(1);
        }

        /* Handle the connection */
        handle_connection(new_socket);
    }

    return 0;
}