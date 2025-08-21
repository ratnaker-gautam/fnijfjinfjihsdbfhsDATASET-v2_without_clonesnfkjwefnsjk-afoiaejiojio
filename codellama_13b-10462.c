//Code Llama-13B DATASET v1.0 Category: TCP/IP Programming ; Style: Ken Thompson
/*
 * A TCP/IP Programming Example in the Style of Ken Thompson
 *
 * This program is a simple echo server that listens on port 7 for incoming
 * connections and sends back the received data.
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <unistd.h>

int main(int argc, char *argv[]) {
    int sock, conn_sock;
    struct sockaddr_in server, client;
    socklen_t client_len = sizeof(client);
    char buffer[BUFSIZ];
    int n;

    /* Create a socket for listening for incoming connections */
    sock = socket(AF_INET, SOCK_STREAM, 0);
    if (sock < 0) {
        perror("socket() failed");
        exit(1);
    }

    /* Initialize the server address */
    memset(&server, 0, sizeof(server));
    server.sin_family = AF_INET;
    server.sin_addr.s_addr = INADDR_ANY;
    server.sin_port = htons(7);

    /* Bind the socket to the server address */
    if (bind(sock, (struct sockaddr *)&server, sizeof(server)) < 0) {
        perror("bind() failed");
        exit(1);
    }

    /* Listen for incoming connections */
    if (listen(sock, 5) < 0) {
        perror("listen() failed");
        exit(1);
    }

    printf("Listening for incoming connections on port 7...\n");

    /* Accept an incoming connection */
    conn_sock = accept(sock, (struct sockaddr *)&client, &client_len);
    if (conn_sock < 0) {
        perror("accept() failed");
        exit(1);
    }

    printf("Connection accepted from %s\n", inet_ntoa(client.sin_addr));

    /* Receive data from the client */
    while (1) {
        memset(buffer, 0, BUFSIZ);
        n = recv(conn_sock, buffer, BUFSIZ, 0);
        if (n <= 0) {
            break;
        }
        printf("Received %d bytes of data: %s\n", n, buffer);

        /* Send the received data back to the client */
        send(conn_sock, buffer, n, 0);
    }

    printf("Closing connection...\n");
    close(conn_sock);
    close(sock);

    return 0;
}