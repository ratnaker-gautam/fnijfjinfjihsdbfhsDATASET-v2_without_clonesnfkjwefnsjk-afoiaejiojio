//Falcon-180B DATASET v1.0 Category: Building a SMTP Client ; Style: ephemeral
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <time.h>

#define SERVER "smtp.gmail.com"
#define PORT 587
#define USER "your_email@gmail.com"
#define PASS "your_password"
#define FROM "sender@gmail.com"
#define TO "recipient@gmail.com"
#define SUBJECT "Test Email"
#define BODY "This is a test email"
#define EHLO "EHLO smtp.gmail.com\r\n"
#define AUTH "AUTH LOGIN\r\n"
#define USERNAME "username="
#define PASSWORD "password="
#define DATA "DATA\r\n"
#define QUIT "QUIT\r\n"

int main() {
    int sock;
    struct sockaddr_in server_addr;
    char buffer[1000];
    int n;

    sock = socket(AF_INET, SOCK_STREAM, 0);

    memset(&server_addr, 0, sizeof(server_addr));
    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(PORT);
    inet_pton(AF_INET, SERVER, &server_addr.sin_addr);

    connect(sock, (struct sockaddr *)&server_addr, sizeof(server_addr));

    printf("Connected to %s:%d\n", SERVER, PORT);

    send(sock, EHLO, strlen(EHLO), 0);
    send(sock, AUTH, strlen(AUTH), 0);
    send(sock, USERNAME, strlen(USER), 0);
    send(sock, PASSWORD, strlen(PASS), 0);

    recv(sock, buffer, sizeof(buffer), 0);
    printf("Server response: %s\n", buffer);

    send(sock, FROM, strlen(FROM), 0);
    send(sock, TO, strlen(TO), 0);
    send(sock, SUBJECT, strlen(SUBJECT), 0);
    send(sock, BODY, strlen(BODY), 0);
    send(sock, DATA, strlen(DATA), 0);

    recv(sock, buffer, sizeof(buffer), 0);
    printf("Server response: %s\n", buffer);

    send(sock, QUIT, strlen(QUIT), 0);

    close(sock);

    return 0;
}