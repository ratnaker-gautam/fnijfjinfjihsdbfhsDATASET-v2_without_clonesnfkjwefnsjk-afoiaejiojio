//Falcon-180B DATASET v1.0 Category: Building a POP3 Client ; Style: standalone
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <sys/socket.h>
#include <arpa/inet.h>
#include <unistd.h>
#include <errno.h>

#define BUFFER_SIZE 1024
#define POP3_PORT 110

void die(const char* msg) {
    perror(msg);
    exit(1);
}

int main(int argc, char* argv[]) {
    if (argc!= 4) {
        fprintf(stderr, "Usage: %s <server> <username> <password>\n", argv[0]);
        return 1;
    }

    char* server = argv[1];
    char* username = argv[2];
    char* password = argv[3];

    int sock = socket(AF_INET, SOCK_STREAM, 0);
    if (sock == -1)
        die("socket");

    struct sockaddr_in server_addr;
    memset(&server_addr, 0, sizeof(server_addr));
    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(POP3_PORT);
    inet_pton(AF_INET, server, &server_addr.sin_addr);

    if (connect(sock, (struct sockaddr*)&server_addr, sizeof(server_addr)) == -1)
        die("connect");

    char buffer[BUFFER_SIZE];
    sprintf(buffer, "USER %s\r\n", username);
    send(sock, buffer, strlen(buffer), 0);

    char response[BUFFER_SIZE];
    if (recv(sock, response, BUFFER_SIZE, 0) <= 0)
        die("recv");

    if (strncmp(response, "+OK", 3)!= 0) {
        fprintf(stderr, "Authentication failed\n");
        close(sock);
        return 1;
    }

    sprintf(buffer, "PASS %s\r\n", password);
    send(sock, buffer, strlen(buffer), 0);

    if (recv(sock, response, BUFFER_SIZE, 0) <= 0)
        die("recv");

    if (strncmp(response, "+OK", 3)!= 0) {
        fprintf(stderr, "Authentication failed\n");
        close(sock);
        return 1;
    }

    char command[BUFFER_SIZE];
    while (fgets(command, BUFFER_SIZE, stdin)!= NULL) {
        send(sock, command, strlen(command), 0);

        if (recv(sock, response, BUFFER_SIZE, 0) <= 0)
            die("recv");

        printf("%s", response);
    }

    close(sock);
    return 0;
}