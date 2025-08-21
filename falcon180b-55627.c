//Falcon-180B DATASET v1.0 Category: Building a POP3 Client ; Style: thoughtful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <arpa/inet.h>
#include <unistd.h>
#include <time.h>

#define SERVER "localhost"
#define PORT 110
#define USER "username"
#define PASS "password"

#define MAX_MSG_LEN 1024

int main() {
    int sock = socket(AF_INET, SOCK_STREAM, 0);
    if (sock == -1) {
        printf("Error creating socket\n");
        return 1;
    }

    struct sockaddr_in server_addr;
    memset(&server_addr, 0, sizeof(server_addr));
    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(PORT);
    inet_pton(AF_INET, SERVER, &server_addr.sin_addr);

    if (connect(sock, (struct sockaddr *)&server_addr, sizeof(server_addr)) == -1) {
        printf("Error connecting to server\n");
        close(sock);
        return 1;
    }

    char buf[MAX_MSG_LEN];
    sprintf(buf, "USER %s\r\n", USER);
    send(sock, buf, strlen(buf), 0);
    char auth_response[MAX_MSG_LEN];
    recv(sock, auth_response, MAX_MSG_LEN, 0);
    printf("Auth response: %s\n", auth_response);

    sprintf(buf, "PASS %s\r\n", PASS);
    send(sock, buf, strlen(buf), 0);
    char pass_response[MAX_MSG_LEN];
    recv(sock, pass_response, MAX_MSG_LEN, 0);
    printf("Pass response: %s\n", pass_response);

    char pop3_cmd[MAX_MSG_LEN];
    sprintf(pop3_cmd, "STAT\r\n");
    send(sock, pop3_cmd, strlen(pop3_cmd), 0);
    char stat_response[MAX_MSG_LEN];
    recv(sock, stat_response, MAX_MSG_LEN, 0);
    printf("STAT response: %s\n", stat_response);

    sprintf(pop3_cmd, "LIST\r\n");
    send(sock, pop3_cmd, strlen(pop3_cmd), 0);
    char list_response[MAX_MSG_LEN];
    recv(sock, list_response, MAX_MSG_LEN, 0);
    printf("LIST response: %s\n", list_response);

    close(sock);
    return 0;
}