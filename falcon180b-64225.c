//Falcon-180B DATASET v1.0 Category: Building a POP3 Client ; Style: modular
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <errno.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <unistd.h>
#include <fcntl.h>

#define MAX_LINE 1024

int main() {
    int sock;
    struct sockaddr_in server;
    char *hostname = "localhost";
    char *username = "username";
    char *password = "password";
    char buffer[MAX_LINE];
    int port = 110;

    // create socket
    sock = socket(AF_INET, SOCK_STREAM, 0);
    if (sock == -1) {
        printf("Error creating socket\n");
        exit(1);
    }

    // connect to server
    server.sin_family = AF_INET;
    server.sin_port = htons(port);
    inet_pton(AF_INET, hostname, &server.sin_addr);

    if (connect(sock, (struct sockaddr *)&server, sizeof(server)) == -1) {
        printf("Error connecting to server\n");
        exit(1);
    }

    // send login credentials
    send(sock, username, strlen(username), 0);
    send(sock, "\r\n", 2, 0);

    send(sock, password, strlen(password), 0);
    send(sock, "\r\n", 2, 0);

    // receive server response
    char *line = NULL;
    size_t len = 0;
    ssize_t read;
    while ((read = getline(&line, &len, sock))!= -1) {
        printf("Received: %s", line);
    }

    // close connection
    close(sock);

    return 0;
}