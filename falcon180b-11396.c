//Falcon-180B DATASET v1.0 Category: Building a IMAP Client ; Style: unmistakable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <sys/socket.h>
#include <arpa/inet.h>
#include <openssl/ssl.h>
#include <openssl/err.h>

#define SERVER "imap.example.com"
#define PORT 993
#define USER "user"
#define PASS "password"
#define BUF_SIZE 1024

int main(int argc, char *argv[]) {
    SSL *ssl;
    SSL_CTX *ctx;
    int sock;
    struct sockaddr_in addr;
    char buffer[BUF_SIZE];
    char *response;
    int len;

    SSL_library_init();
    SSL_load_error_strings();
    ctx = SSL_CTX_new(SSLv23_method());

    if (ctx == NULL) {
        fprintf(stderr, "Error creating SSL context\n");
        exit(1);
    }

    SSL_CTX_set_options(ctx, SSL_OP_NO_SSLv2);
    SSL_CTX_set_default_verify_paths(ctx);

    ssl = SSL_new(ctx);
    SSL_set_fd(ssl, 0);

    if (SSL_connect(ssl) <= 0) {
        fprintf(stderr, "Error establishing SSL connection\n");
        exit(1);
    }

    sock = socket(AF_INET, SOCK_STREAM, 0);

    if (sock == -1) {
        fprintf(stderr, "Error creating socket\n");
        exit(1);
    }

    memset(&addr, 0, sizeof(addr));
    addr.sin_family = AF_INET;
    addr.sin_port = htons(PORT);
    addr.sin_addr.s_addr = inet_addr(SERVER);

    if (connect(sock, (struct sockaddr *)&addr, sizeof(addr)) == -1) {
        fprintf(stderr, "Error connecting to server\n");
        exit(1);
    }

    SSL_set_fd(ssl, sock);

    while (1) {
        printf("Enter command: ");
        fgets(buffer, BUF_SIZE, stdin);

        len = strlen(buffer);
        if (len > 0 && buffer[len - 1] == '\n') {
            buffer[--len] = '\0';
        }

        SSL_write(ssl, buffer, len);

        response = SSL_read(ssl, buffer, BUF_SIZE - 1);
        if (response == NULL) {
            fprintf(stderr, "Error reading response\n");
            exit(1);
        }

        printf("%s", response);
    }

    SSL_shutdown(ssl);
    SSL_free(ssl);
    SSL_CTX_free(ctx);
    close(sock);

    return 0;
}