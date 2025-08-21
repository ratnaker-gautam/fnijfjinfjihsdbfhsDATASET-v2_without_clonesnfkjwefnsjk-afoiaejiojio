//Falcon-180B DATASET v1.0 Category: Building a POP3 Client ; Style: scalable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <errno.h>
#include <sys/socket.h>
#include <arpa/inet.h>
#include <unistd.h>
#include <fcntl.h>

#define BUFLEN 1024
#define POP3_PORT 110
#define POP3_USER "username"
#define POP3_PASS "password"
#define POP3_SERVER "pop3.example.com"

int main(int argc, char *argv[]) {
    int sockfd, n;
    struct sockaddr_in serv_addr;
    char send_buffer[BUFLEN], recv_buffer[BUFLEN];
    char username[64], password[64];
    strcpy(username, POP3_USER);
    strcpy(password, POP3_PASS);
    int user_len = strlen(username);
    int pass_len = strlen(password);
    int auth_len = user_len + pass_len + 2;

    sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd < 0) {
        printf("Error: Failed to create socket\n");
        exit(1);
    }

    memset(&serv_addr, 0, sizeof(serv_addr));
    serv_addr.sin_family = AF_INET;
    serv_addr.sin_port = htons(POP3_PORT);
    inet_pton(AF_INET, POP3_SERVER, &serv_addr.sin_addr);

    if (connect(sockfd, (struct sockaddr *)&serv_addr, sizeof(serv_addr)) < 0) {
        printf("Error: Failed to connect to server\n");
        exit(1);
    }

    char *auth_str = malloc(auth_len);
    sprintf(auth_str, "USER %s\r\nPASS %s\r\n", username, password);
    send(sockfd, auth_str, auth_len, 0);
    free(auth_str);

    while (1) {
        memset(recv_buffer, 0, BUFLEN);
        n = recv(sockfd, recv_buffer, BUFLEN, 0);
        if (n <= 0) {
            printf("Error: Failed to receive data\n");
            exit(1);
        }
        printf("%s", recv_buffer);
    }

    close(sockfd);
    return 0;
}