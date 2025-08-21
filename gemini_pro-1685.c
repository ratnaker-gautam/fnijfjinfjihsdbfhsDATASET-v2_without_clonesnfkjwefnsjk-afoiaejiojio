//GEMINI-pro DATASET v1.0 Category: Building a IMAP Client ; Style: surprised
#include <stdio.h>
#include <stdlib.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define IMAP_PORT 143

int main() {
    // create a socket
    int sock = socket(AF_INET, SOCK_STREAM, 0);
    if (sock == -1) {
        perror("socket");
        exit(1);
    }

    // connect to the server
    struct sockaddr_in server_addr;
    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(IMAP_PORT);
    server_addr.sin_addr.s_addr = inet_addr("127.0.0.1");

    if (connect(sock, (struct sockaddr *)&server_addr, sizeof(server_addr)) == -1) {
        perror("connect");
        exit(1);
    }

    // receive the welcome message
    char buf[1024];
    recv(sock, buf, sizeof(buf), 0);
    printf("Welcome message: %s", buf);

    // send the login command
    sprintf(buf, "LOGIN username password\r\n");
    send(sock, buf, strlen(buf), 0);

    // receive the login response
    recv(sock, buf, sizeof(buf), 0);
    printf("Login response: %s", buf);

    // send the list command
    sprintf(buf, "LIST \"\"\r\n");
    send(sock, buf, strlen(buf), 0);

    // receive the list response
    while (recv(sock, buf, sizeof(buf), 0) > 0) {
        printf("List response: %s", buf);
    }

    // send the logout command
    sprintf(buf, "LOGOUT\r\n");
    send(sock, buf, strlen(buf), 0);

    // receive the logout response
    recv(sock, buf, sizeof(buf), 0);
    printf("Logout response: %s", buf);

    // close the socket
    close(sock);

    return 0;
}