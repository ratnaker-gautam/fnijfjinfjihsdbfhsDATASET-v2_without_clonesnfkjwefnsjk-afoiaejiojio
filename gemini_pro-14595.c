//GEMINI-pro DATASET v1.0 Category: Building a HTTP Client ; Style: interoperable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <arpa/inet.h>
#include <sys/socket.h>
#include <netinet/in.h>

#define BUFF_SIZE 1024

int main() {
    int client_socket;
    char buff[BUFF_SIZE];
    char *host = "www.google.com";
    char *port = "80";
    struct sockaddr_in server_addr;
    int n;

    // Create a socket
    client_socket = socket(AF_INET, SOCK_STREAM, 0);
    if (client_socket < 0) {
        perror("socket");
        return -1;
    }

    // Set the server address
    memset(&server_addr, 0, sizeof(server_addr));
    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(atoi(port));
    if (inet_pton(AF_INET, host, &server_addr.sin_addr) <= 0) {
        perror("inet_pton");
        return -1;
    }

    // Connect to the server
    if (connect(client_socket, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
        perror("connect");
        return -1;
    }

    // Send HTTP request
    sprintf(buff, "GET / HTTP/1.1\r\nHost: %s\r\n\r\n", host);
    if (send(client_socket, buff, strlen(buff), 0) < 0) {
        perror("send");
        return -1;
    }

    // Receive HTTP response
    while ((n = recv(client_socket, buff, BUFF_SIZE, 0)) > 0) {
        fwrite(buff, 1, n, stdout);
    }

    // Close the socket
    close(client_socket);

    return 0;
}