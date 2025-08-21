//Falcon-180B DATASET v1.0 Category: Building a SMTP Client ; Style: invasive
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <sys/socket.h>
#include <arpa/inet.h>
#include <unistd.h>
#include <errno.h>
#include <time.h>

#define MAX_LINE 1024
#define SERVER_PORT 25
#define SERVER_NAME "localhost"
#define USER "user"
#define PASS "pass"
#define FROM "sender@example.com"
#define TO "recipient@example.com"
#define SUBJECT "Test message"
#define MSG "Hello, world!"

int main(int argc, char *argv[]) {
    int sock = 0;
    struct sockaddr_in server;
    char buffer[MAX_LINE];
    char *p;
    char *username = USER;
    char *password = PASS;
    char *sender = FROM;
    char *recipient = TO;
    char *subject = SUBJECT;
    char *message = MSG;

    if (argc > 1) {
        username = argv[1];
    }
    if (argc > 2) {
        password = argv[2];
    }
    if (argc > 3) {
        sender = argv[3];
    }
    if (argc > 4) {
        recipient = argv[4];
    }
    if (argc > 5) {
        subject = argv[5];
    }
    if (argc > 6) {
        message = argv[6];
    }

    sock = socket(AF_INET, SOCK_STREAM, 0);
    if (sock == -1) {
        perror("socket");
        exit(1);
    }

    server.sin_family = AF_INET;
    server.sin_port = htons(SERVER_PORT);
    server.sin_addr.s_addr = inet_addr(SERVER_NAME);

    if (connect(sock, (struct sockaddr *)&server, sizeof(server)) == -1) {
        perror("connect");
        exit(1);
    }

    printf("220 %s SMTP ready\r\n", SERVER_NAME);
    send(sock, "220 ", strlen("220 "), 0);

    while (fgets(buffer, MAX_LINE, stdin)!= NULL) {
        p = strchr(buffer, '\n');
        if (p!= NULL) {
            *p = '\0';
        }
        printf("%s", buffer);
        send(sock, buffer, strlen(buffer), 0);
        if (strcmp(buffer, "QUIT") == 0) {
            break;
        }
    }

    close(sock);
    return 0;
}