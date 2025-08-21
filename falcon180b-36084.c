//Falcon-180B DATASET v1.0 Category: Building a IMAP Client ; Style: ultraprecise
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <time.h>
#include <sys/socket.h>
#include <arpa/inet.h>
#include <openssl/ssl.h>
#include <openssl/err.h>

#define MAX_BUF_SIZE 1024
#define IMAP_PORT 993

int main() {
    SSL_CTX *ssl_ctx;
    SSL *ssl;
    BIO *bio;
    char *host = "imap.gmail.com";
    int port = IMAP_PORT;
    char *username = "your_username";
    char *password = "your_password";
    char *mailbox = "INBOX";
    char buf[MAX_BUF_SIZE];
    int len;
    int fd;
    struct sockaddr_in addr;

    SSL_library_init();
    SSL_load_error_strings();
    ssl_ctx = SSL_CTX_new(SSLv23_client_method());

    if (ssl_ctx == NULL) {
        ERR_print_errors_fp(stderr);
        exit(1);
    }

    ssl = SSL_new(ssl_ctx);
    bio = BIO_new_socket(fd, BIO_NOCLOSE);
    SSL_set_bio(ssl, bio, bio);

    if (SSL_connect(ssl) <= 0) {
        ERR_print_errors_fp(stderr);
        exit(1);
    }

    printf("Connected to server\n");

    sprintf(buf, "A001 LOGIN %s %s\r\n", username, password);
    write(fd, buf, strlen(buf));

    while ((len = read(fd, buf, MAX_BUF_SIZE)) > 0) {
        buf[len] = '\0';
        printf("%s", buf);
    }

    sprintf(buf, "A002 SELECT %s\r\n", mailbox);
    write(fd, buf, strlen(buf));

    while ((len = read(fd, buf, MAX_BUF_SIZE)) > 0) {
        buf[len] = '\0';
        printf("%s", buf);
    }

    SSL_shutdown(ssl);
    SSL_free(ssl);
    SSL_CTX_free(ssl_ctx);
    close(fd);

    return 0;
}