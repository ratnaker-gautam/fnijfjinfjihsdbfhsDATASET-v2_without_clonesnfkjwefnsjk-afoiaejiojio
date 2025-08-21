//Code Llama-13B DATASET v1.0 Category: Simple Web Server ; Style: artistic
/*
 * Simple Web Server
 *
 * This program listens on a TCP port and responds to incoming
 * HTTP requests with a simple HTML page.
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <arpa/inet.h>
#include <unistd.h>

#define PORT 8080
#define BUFSIZE 1024

int main() {
    int sock, new_sock, clilen, n;
    struct sockaddr_in server_addr, client_addr;
    char buffer[BUFSIZE];

    sock = socket(AF_INET, SOCK_STREAM, 0);
    if (sock < 0) {
        perror("socket");
        exit(1);
    }

    server_addr.sin_family = AF_INET;
    server_addr.sin_addr.s_addr = INADDR_ANY;
    server_addr.sin_port = htons(PORT);

    if (bind(sock, (struct sockaddr *) &server_addr, sizeof(server_addr)) < 0) {
        perror("bind");
        exit(1);
    }

    listen(sock, 5);

    while (1) {
        clilen = sizeof(client_addr);
        new_sock = accept(sock, (struct sockaddr *) &client_addr, &clilen);
        if (new_sock < 0) {
            perror("accept");
            exit(1);
        }

        n = recv(new_sock, buffer, BUFSIZE, 0);
        if (n < 0) {
            perror("recv");
            exit(1);
        }

        char *html = "<!DOCTYPE html>\n<html>\n<head>\n<title>Simple Web Server</title>\n</head>\n<body>\n<h1>Hello, World!</h1>\n</body>\n</html>\n";
        send(new_sock, html, strlen(html), 0);

        close(new_sock);
    }

    close(sock);
    return 0;
}