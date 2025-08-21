//Code Llama-13B DATASET v1.0 Category: Building a HTTP Client ; Style: all-encompassing
/*
 * Example of building a HTTP client in C using the sockets library.
 * This program sends a GET request to a server and prints the response.
 */

#include <stdio.h>
#include <string.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define PORT 80
#define HOST "www.example.com"

int main() {
    int sock, n;
    char recvbuf[1024];
    struct sockaddr_in server;

    /* Create a socket */
    sock = socket(AF_INET, SOCK_STREAM, 0);
    if (sock < 0) {
        perror("socket failed");
        return 1;
    }

    /* Initialize server address */
    memset(&server, 0, sizeof(server));
    server.sin_family = AF_INET;
    server.sin_port = htons(PORT);
    server.sin_addr.s_addr = inet_addr(HOST);

    /* Connect to server */
    if (connect(sock, (struct sockaddr *)&server, sizeof(server)) < 0) {
        perror("connect failed");
        return 1;
    }

    /* Send a GET request */
    char *request = "GET / HTTP/1.1\r\nHost: www.example.com\r\n\r\n";
    n = send(sock, request, strlen(request), 0);
    if (n < 0) {
        perror("send failed");
        return 1;
    }

    /* Receive the response */
    n = recv(sock, recvbuf, 1024, 0);
    if (n < 0) {
        perror("recv failed");
        return 1;
    }

    /* Print the response */
    printf("%s\n", recvbuf);

    /* Close the socket */
    close(sock);

    return 0;
}