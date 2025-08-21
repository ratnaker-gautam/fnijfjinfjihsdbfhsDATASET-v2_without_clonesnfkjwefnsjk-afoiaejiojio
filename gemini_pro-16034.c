//GEMINI-pro DATASET v1.0 Category: Building a SMTP Client ; Style: all-encompassing
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <netdb.h>

#define SMTP_PORT 25
#define SMTP_MAX_CMD_LEN 1024
#define SMTP_MAX_DATA_LEN 8192

int main(int argc, char *argv[]) {
    if (argc < 4) {
        fprintf(stderr, "Usage: %s <server> <from> <to>\n", argv[0]);
        return 1;
    }

    char *server = argv[1];
    char *from = argv[2];
    char *to = argv[3];

    // Create a socket
    int sock = socket(AF_INET, SOCK_STREAM, 0);
    if (sock < 0) {
        perror("socket");
        return 1;
    }

    // Connect to the server
    struct sockaddr_in addr;
    memset(&addr, 0, sizeof(addr));
    addr.sin_family = AF_INET;
    addr.sin_port = htons(SMTP_PORT);
    if (inet_pton(AF_INET, server, &addr.sin_addr) <= 0) {
        perror("inet_pton");
        return 1;
    }
    if (connect(sock, (struct sockaddr *)&addr, sizeof(addr)) < 0) {
        perror("connect");
        return 1;
    }

    // Read the greeting from the server
    char buf[SMTP_MAX_CMD_LEN];
    if (recv(sock, buf, SMTP_MAX_CMD_LEN, 0) < 0) {
        perror("recv");
        return 1;
    }
    printf("%s", buf);

    // Send the EHLO command
    sprintf(buf, "EHLO %s\r\n", server);
    if (send(sock, buf, strlen(buf), 0) < 0) {
        perror("send");
        return 1;
    }
    if (recv(sock, buf, SMTP_MAX_CMD_LEN, 0) < 0) {
        perror("recv");
        return 1;
    }
    printf("%s", buf);

    // Send the MAIL FROM command
    sprintf(buf, "MAIL FROM: <%s>\r\n", from);
    if (send(sock, buf, strlen(buf), 0) < 0) {
        perror("send");
        return 1;
    }
    if (recv(sock, buf, SMTP_MAX_CMD_LEN, 0) < 0) {
        perror("recv");
        return 1;
    }
    printf("%s", buf);

    // Send the RCPT TO command
    sprintf(buf, "RCPT TO: <%s>\r\n", to);
    if (send(sock, buf, strlen(buf), 0) < 0) {
        perror("send");
        return 1;
    }
    if (recv(sock, buf, SMTP_MAX_CMD_LEN, 0) < 0) {
        perror("recv");
        return 1;
    }
    printf("%s", buf);

    // Send the DATA command
    if (send(sock, "DATA\r\n", 6, 0) < 0) {
        perror("send");
        return 1;
    }
    if (recv(sock, buf, SMTP_MAX_CMD_LEN, 0) < 0) {
        perror("recv");
        return 1;
    }
    printf("%s", buf);

    // Send the email body
    char *body = "This is the body of the email.";
    if (send(sock, body, strlen(body), 0) < 0) {
        perror("send");
        return 1;
    }

    // Send the dot command to end the email body
    if (send(sock, ".\r\n", 3, 0) < 0) {
        perror("send");
        return 1;
    }
    if (recv(sock, buf, SMTP_MAX_CMD_LEN, 0) < 0) {
        perror("recv");
        return 1;
    }
    printf("%s", buf);

    // Send the QUIT command
    if (send(sock, "QUIT\r\n", 6, 0) < 0) {
        perror("send");
        return 1;
    }
    if (recv(sock, buf, SMTP_MAX_CMD_LEN, 0) < 0) {
        perror("recv");
        return 1;
    }
    printf("%s", buf);

    // Close the socket
    close(sock);

    return 0;
}