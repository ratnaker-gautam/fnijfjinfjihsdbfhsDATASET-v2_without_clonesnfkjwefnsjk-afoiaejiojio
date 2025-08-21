//Falcon-180B DATASET v1.0 Category: Building a POP3 Client ; Style: creative
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <sys/socket.h>
#include <arpa/inet.h>
#include <unistd.h>
#include <fcntl.h>
#include <errno.h>

#define BUFFER_SIZE 1024
#define DELIM "\r\n"
#define POP3_PORT 110
#define USER "your_username"
#define PASS "your_password"

int main() {
    int sock;
    struct sockaddr_in server_addr;
    char buffer[BUFFER_SIZE];
    char response[BUFFER_SIZE];
    char *token;
    char *ptr;
    int bytes_received;
    int ret;

    sock = socket(AF_INET, SOCK_STREAM, 0);

    if (sock == -1) {
        printf("Error: Could not create socket\n");
        return 1;
    }

    memset(&server_addr, 0, sizeof(server_addr));

    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(POP3_PORT);
    server_addr.sin_addr.s_addr = inet_addr("pop.gmail.com");

    ret = connect(sock, (struct sockaddr *)&server_addr, sizeof(server_addr));

    if (ret == -1) {
        printf("Error: Could not connect to server\n");
        return 1;
    }

    printf("Connected to server\n");

    send(sock, "USER ", strlen("USER "), 0);
    send(sock, USER, strlen(USER), 0);
    send(sock, "\r\n", strlen("\r\n"), 0);

    bytes_received = recv(sock, buffer, BUFFER_SIZE, 0);

    if (bytes_received <= 0) {
        printf("Error: Could not receive response\n");
        return 1;
    }

    printf("Received: %s", buffer);

    while (1) {
        printf("Enter command: ");
        scanf("%s", buffer);

        send(sock, buffer, strlen(buffer), 0);
        send(sock, "\r\n", strlen("\r\n"), 0);

        bytes_received = recv(sock, buffer, BUFFER_SIZE, 0);

        if (bytes_received <= 0) {
            printf("Error: Could not receive response\n");
            return 1;
        }

        printf("Received: %s", buffer);

        token = strtok(buffer, DELIM);

        while (token!= NULL) {
            printf("Token: %s\n", token);
            token = strtok(NULL, DELIM);
        }
    }

    close(sock);

    return 0;
}