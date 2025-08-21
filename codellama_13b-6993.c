//Code Llama-13B DATASET v1.0 Category: Building a SMTP Client ; Style: Claude Shannon
#include <stdio.h>
    #include <stdlib.h>
    #include <string.h>
    #include <unistd.h>
    #include <sys/types.h>
    #include <sys/socket.h>
    #include <netinet/in.h>
    #include <arpa/inet.h>

    #define PORT 25
    #define BUF_SIZE 1024

    int main(int argc, char *argv[]) {
        if (argc < 3) {
            fprintf(stderr, "Usage: %s <host> <message>\n", argv[0]);
            exit(1);
        }

        struct sockaddr_in server_addr;
        memset(&server_addr, 0, sizeof(server_addr));
        server_addr.sin_family = AF_INET;
        server_addr.sin_port = htons(PORT);
        server_addr.sin_addr.s_addr = inet_addr(argv[1]);

        int sock = socket(AF_INET, SOCK_STREAM, 0);
        if (sock < 0) {
            perror("socket");
            exit(1);
        }

        if (connect(sock, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
            perror("connect");
            exit(1);
        }

        char buf[BUF_SIZE];
        snprintf(buf, BUF_SIZE, "HELO %s\r\n", argv[1]);
        if (write(sock, buf, strlen(buf)) < 0) {
            perror("write");
            exit(1);
        }

        if (read(sock, buf, BUF_SIZE) < 0) {
            perror("read");
            exit(1);
        }

        printf("Server response: %s\n", buf);

        snprintf(buf, BUF_SIZE, "MAIL FROM: %s\r\n", argv[2]);
        if (write(sock, buf, strlen(buf)) < 0) {
            perror("write");
            exit(1);
        }

        if (read(sock, buf, BUF_SIZE) < 0) {
            perror("read");
            exit(1);
        }

        printf("Server response: %s\n", buf);

        snprintf(buf, BUF_SIZE, "RCPT TO: %s\r\n", argv[3]);
        if (write(sock, buf, strlen(buf)) < 0) {
            perror("write");
            exit(1);
        }

        if (read(sock, buf, BUF_SIZE) < 0) {
            perror("read");
            exit(1);
        }

        printf("Server response: %s\n", buf);

        snprintf(buf, BUF_SIZE, "DATA\r\n");
        if (write(sock, buf, strlen(buf)) < 0) {
            perror("write");
            exit(1);
        }

        if (read(sock, buf, BUF_SIZE) < 0) {
            perror("read");
            exit(1);
        }

        printf("Server response: %s\n", buf);

        snprintf(buf, BUF_SIZE, "From: %s\r\n", argv[2]);
        if (write(sock, buf, strlen(buf)) < 0) {
            perror("write");
            exit(1);
        }

        snprintf(buf, BUF_SIZE, "To: %s\r\n", argv[3]);
        if (write(sock, buf, strlen(buf)) < 0) {
            perror("write");
            exit(1);
        }

        snprintf(buf, BUF_SIZE, "Subject: Test\r\n");
        if (write(sock, buf, strlen(buf)) < 0) {
            perror("write");
            exit(1);
        }

        snprintf(buf, BUF_SIZE, "This is a test message.\r\n");
        if (write(sock, buf, strlen(buf)) < 0) {
            perror("write");
            exit(1);
        }

        snprintf(buf, BUF_SIZE, ".\r\n");
        if (write(sock, buf, strlen(buf)) < 0) {
            perror("write");
            exit(1);
        }

        if (read(sock, buf, BUF_SIZE) < 0) {
            perror("read");
            exit(1);
        }

        printf("Server response: %s\n", buf);

        snprintf(buf, BUF_SIZE, "QUIT\r\n");
        if (write(sock, buf, strlen(buf)) < 0) {
            perror("write");
            exit(1);
        }

        if (read(sock, buf, BUF_SIZE) < 0) {
            perror("read");
            exit(1);
        }

        printf("Server response: %s\n", buf);

        close(sock);

        return 0;
    }