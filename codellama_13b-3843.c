//Code Llama-13B DATASET v1.0 Category: Building a IMAP Client ; Style: detailed
// Building a IMAP Client example program in C

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <unistd.h>

#define PORT 143
#define BUFSIZE 1024

int main(int argc, char *argv[]) {
    // Create a socket
    int sock = socket(AF_INET, SOCK_STREAM, 0);
    if (sock < 0) {
        perror("socket() failed");
        return 1;
    }

    // Connect to the IMAP server
    struct sockaddr_in server_addr;
    memset(&server_addr, 0, sizeof(server_addr));
    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(PORT);
    inet_pton(AF_INET, "127.0.0.1", &server_addr.sin_addr);

    if (connect(sock, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
        perror("connect() failed");
        return 1;
    }

    // Send the IMAP command
    char *cmd = "a001 LOGIN username password\r\n";
    if (send(sock, cmd, strlen(cmd), 0) < 0) {
        perror("send() failed");
        return 1;
    }

    // Receive the response
    char buf[BUFSIZE];
    memset(buf, 0, BUFSIZE);
    if (recv(sock, buf, BUFSIZE, 0) < 0) {
        perror("recv() failed");
        return 1;
    }

    printf("Received: %s\n", buf);

    // Close the socket
    close(sock);

    return 0;
}