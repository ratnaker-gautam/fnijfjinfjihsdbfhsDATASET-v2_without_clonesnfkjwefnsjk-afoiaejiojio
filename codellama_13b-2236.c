//Code Llama-13B DATASET v1.0 Category: Client Server Application ; Style: satisfied
/*
 * Example Client Server Application in C
 *
 * This is an example program that demonstrates how to create a simple client-server
 * application in C. The client sends a request to the server, and the server
 * responds with a message.
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define PORT 8080

int main(int argc, char *argv[]) {
    int sock, client;
    struct sockaddr_in server, client_addr;
    socklen_t client_len = sizeof(client_addr);
    char buffer[1024];

    /* Create the socket */
    sock = socket(AF_INET, SOCK_STREAM, 0);
    if (sock == -1) {
        perror("socket");
        exit(1);
    }

    /* Set up the server address */
    server.sin_family = AF_INET;
    server.sin_addr.s_addr = INADDR_ANY;
    server.sin_port = htons(PORT);

    /* Bind the socket to the server address */
    if (bind(sock, (struct sockaddr *)&server, sizeof(server)) == -1) {
        perror("bind");
        exit(1);
    }

    /* Listen for incoming connections */
    if (listen(sock, 5) == -1) {
        perror("listen");
        exit(1);
    }

    /* Accept an incoming connection */
    client = accept(sock, (struct sockaddr *)&client_addr, &client_len);
    if (client == -1) {
        perror("accept");
        exit(1);
    }

    /* Read the request from the client */
    read(client, buffer, sizeof(buffer));

    /* Send a response to the client */
    char response[] = "Hello, client!";
    write(client, response, sizeof(response));

    /* Close the client socket */
    close(client);

    /* Close the server socket */
    close(sock);

    return 0;
}