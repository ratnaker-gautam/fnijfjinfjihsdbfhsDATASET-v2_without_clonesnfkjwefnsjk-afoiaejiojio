//Falcon-180B DATASET v1.0 Category: Building a POP3 Client ; Style: systematic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <unistd.h>
#include <errno.h>

#define PORT 110
#define MAX_LINE 1024
#define DELIM "\r\n"

int main(int argc, char *argv[])
{
    int sock;
    struct sockaddr_in server_addr;
    char buffer[MAX_LINE];
    char *user = "your_username";
    char *pass = "your_password";

    sock = socket(AF_INET, SOCK_STREAM, 0);
    if (sock == -1) {
        printf("Error creating socket\n");
        exit(1);
    }

    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(PORT);
    server_addr.sin_addr.s_addr = INADDR_ANY;

    if (connect(sock, (struct sockaddr *)&server_addr, sizeof(server_addr)) == -1) {
        printf("Error connecting to server\n");
        exit(1);
    }

    printf("Connected to server\n");

    send(sock, "USER ", strlen("USER "), 0);
    send(sock, user, strlen(user), 0);
    send(sock, "\r\n", strlen("\r\n"), 0);

    char *response = recv(sock, buffer, MAX_LINE, 0);
    if (response == NULL) {
        printf("Error receiving response\n");
        exit(1);
    }

    printf("Server response: %s", response);

    send(sock, "PASS ", strlen("PASS "), 0);
    send(sock, pass, strlen(pass), 0);
    send(sock, "\r\n", strlen("\r\n"), 0);

    response = recv(sock, buffer, MAX_LINE, 0);
    if (response == NULL) {
        printf("Error receiving response\n");
        exit(1);
    }

    printf("Server response: %s", response);

    close(sock);

    return 0;
}