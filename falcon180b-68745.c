//Falcon-180B DATASET v1.0 Category: Building a IMAP Client ; Style: safe
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <time.h>
#include <sys/socket.h>
#include <arpa/inet.h>
#include <openssl/ssl.h>
#include <openssl/err.h>

#define BUFSIZE 1024

int main() {
    SSL_CTX *ctx;
    SSL *ssl;
    BIO *bio;
    char buf[BUFSIZE];
    char *host, *port;
    int sock;
    int len;
    char *cmd;
    char *args[100];
    int argc;
    int i;

    OpenSSL_add_all_algorithms();
    SSL_load_error_strings();
    ctx = SSL_CTX_new(SSLv23_client_method());
    if (ctx == NULL) {
        fprintf(stderr, "SSL_CTX_new failed\n");
        exit(1);
    }
    ssl = SSL_new(ctx);
    if (ssl == NULL) {
        fprintf(stderr, "SSL_new failed\n");
        exit(1);
    }
    bio = BIO_new_socket(sock, BIO_NOCLOSE);
    SSL_set_bio(ssl, bio, bio);
    if (!SSL_connect(ssl)) {
        fprintf(stderr, "SSL_connect failed\n");
        exit(1);
    }

    printf("Connected to server.\n");

    while (fgets(buf, BUFSIZE, stdin)!= NULL) {
        cmd = strtok(buf, " ");
        if (cmd == NULL) {
            continue;
        }
        argc = 0;
        args[argc++] = cmd;
        while ((cmd = strtok(NULL, " "))!= NULL) {
            args[argc++] = cmd;
        }
        if (strcmp(cmd, "CAPABILITY") == 0) {
            send_command(ssl, "CAPABILITY");
        } else if (strcmp(cmd, "LOGOUT") == 0) {
            send_command(ssl, "LOGOUT");
            SSL_shutdown(ssl);
            SSL_free(ssl);
            SSL_CTX_free(ctx);
            close(sock);
            exit(0);
        } else {
            printf("Unknown command: %s\n", cmd);
        }
    }

    SSL_shutdown(ssl);
    SSL_free(ssl);
    SSL_CTX_free(ctx);
    close(sock);
    return 0;
}

void send_command(SSL *ssl, char *cmd) {
    char buf[BUFSIZE];
    int len;

    snprintf(buf, BUFSIZE, "%s\r\n", cmd);
    len = strlen(buf);
    SSL_write(ssl, buf, len);
}