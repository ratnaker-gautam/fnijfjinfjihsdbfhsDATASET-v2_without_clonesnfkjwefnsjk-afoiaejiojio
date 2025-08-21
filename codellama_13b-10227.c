//Code Llama-13B DATASET v1.0 Category: TCP/IP Programming ; Style: all-encompassing
/*
 * TCP/IP Programming Example
 *
 * This program demonstrates a simple TCP/IP client and server
 * using the Berkeley sockets API. The client sends a message
 * to the server, and the server responds with a message of its
 * own. The client and server use a fixed port number.
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define PORT 8080
#define MAX_MSG_SIZE 1024

int main()
{
    int sock;
    struct sockaddr_in server_addr;
    struct sockaddr_in client_addr;
    socklen_t client_len = sizeof(client_addr);
    char server_msg[MAX_MSG_SIZE];
    char client_msg[MAX_MSG_SIZE];

    /* Create a socket */
    sock = socket(AF_INET, SOCK_STREAM, 0);
    if (sock < 0) {
        perror("socket");
        exit(1);
    }

    /* Initialize the server address */
    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(PORT);
    server_addr.sin_addr.s_addr = INADDR_ANY;

    /* Bind the socket to the server address */
    if (bind(sock, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
        perror("bind");
        exit(1);
    }

    /* Listen for incoming connections */
    if (listen(sock, 3) < 0) {
        perror("listen");
        exit(1);
    }

    printf("Server listening on port %d\n", PORT);

    /* Accept an incoming connection */
    int client_sock = accept(sock, (struct sockaddr *)&client_addr, &client_len);
    if (client_sock < 0) {
        perror("accept");
        exit(1);
    }

    printf("Client connected\n");

    /* Receive message from client */
    int bytes_recv = recv(client_sock, client_msg, MAX_MSG_SIZE, 0);
    if (bytes_recv < 0) {
        perror("recv");
        exit(1);
    }

    /* Echo the message back to the client */
    sprintf(server_msg, "Received message: %s", client_msg);
    if (send(client_sock, server_msg, strlen(server_msg), 0) < 0) {
        perror("send");
        exit(1);
    }

    /* Close the socket */
    close(client_sock);
    close(sock);

    return 0;
}