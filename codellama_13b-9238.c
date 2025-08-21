//Code Llama-13B DATASET v1.0 Category: Network Quality of Service (QoS) monitor ; Style: relaxed
/*
 * A unique C Network Quality of Service (QoS) monitor example program
 * in a relaxed style.
 */

#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <string.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <netdb.h>
#include <signal.h>

#define QOS_SERVER_PORT 9000
#define QOS_CLIENT_PORT 9001
#define QOS_SERVER_ADDRESS "127.0.0.1"
#define QOS_CLIENT_ADDRESS "127.0.0.1"
#define QOS_MESSAGE_SIZE 1024

void handle_sigint(int signal) {
    printf("Received signal %d, exiting...\n", signal);
    exit(EXIT_SUCCESS);
}

int main() {
    signal(SIGINT, handle_sigint);

    int server_fd, client_fd;
    struct sockaddr_in server_addr, client_addr;
    socklen_t client_len = sizeof(client_addr);
    char message[QOS_MESSAGE_SIZE];

    /* Create a TCP socket for the server */
    if ((server_fd = socket(AF_INET, SOCK_STREAM, 0)) < 0) {
        perror("Error creating server socket");
        exit(EXIT_FAILURE);
    }

    /* Set up server address */
    memset(&server_addr, 0, sizeof(server_addr));
    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(QOS_SERVER_PORT);
    server_addr.sin_addr.s_addr = htonl(INADDR_ANY);

    /* Bind server address to socket */
    if (bind(server_fd, (struct sockaddr *) &server_addr, sizeof(server_addr)) < 0) {
        perror("Error binding server address to socket");
        exit(EXIT_FAILURE);
    }

    /* Listen on server socket */
    if (listen(server_fd, 1) < 0) {
        perror("Error listening on server socket");
        exit(EXIT_FAILURE);
    }

    /* Create a TCP socket for the client */
    if ((client_fd = socket(AF_INET, SOCK_STREAM, 0)) < 0) {
        perror("Error creating client socket");
        exit(EXIT_FAILURE);
    }

    /* Connect client socket to server socket */
    if (connect(client_fd, (struct sockaddr *) &server_addr, sizeof(server_addr)) < 0) {
        perror("Error connecting client socket to server socket");
        exit(EXIT_FAILURE);
    }

    /* Accept incoming connection on server socket */
    if ((server_fd = accept(server_fd, (struct sockaddr *) &client_addr, &client_len)) < 0) {
        perror("Error accepting incoming connection on server socket");
        exit(EXIT_FAILURE);
    }

    /* Send a message from the client to the server */
    strcpy(message, "Hello, server!");
    if (send(client_fd, message, strlen(message), 0) < 0) {
        perror("Error sending message from client to server");
        exit(EXIT_FAILURE);
    }

    /* Receive a message from the server */
    if (recv(server_fd, message, QOS_MESSAGE_SIZE, 0) < 0) {
        perror("Error receiving message from server");
        exit(EXIT_FAILURE);
    }
    printf("Received message from server: %s\n", message);

    /* Close sockets */
    close(server_fd);
    close(client_fd);

    return 0;
}