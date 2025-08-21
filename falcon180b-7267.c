//Falcon-180B DATASET v1.0 Category: Building a IMAP Client ; Style: dynamic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <netdb.h>
#include <sys/socket.h>
#include <arpa/inet.h>
#include <unistd.h>
#include <fcntl.h>
#include <openssl/ssl.h>
#include <openssl/err.h>

#define BUFFER_SIZE 1024

int main() {
    SSL_CTX *ctx;
    SSL *ssl;
    int sd;
    struct sockaddr_in server_addr;
    char buffer[BUFFER_SIZE];
    int n;

    SSL_library_init();
    ctx = SSL_CTX_new(SSLv23_client_method());
    if (ctx == NULL) {
        ERR_print_errors_fp(stderr);
        exit(1);
    }

    sd = socket(AF_INET, SOCK_STREAM, 0);
    if (sd == -1) {
        perror("socket");
        exit(1);
    }

    memset(&server_addr, 0, sizeof(server_addr));
    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(993);

    if (inet_pton(AF_INET, "imap.gmail.com", &server_addr.sin_addr) <= 0) {
        fprintf(stderr, "Invalid address\n");
        exit(1);
    }

    if (connect(sd, (struct sockaddr *)&server_addr, sizeof(server_addr)) == -1) {
        perror("connect");
        exit(1);
    }

    SSL_set_fd(ssl, sd);
    SSL_set_mode(ssl, SSL_MODE_AUTO_RETRY);

    while (1) {
        memset(buffer, 0, BUFFER_SIZE);
        n = SSL_read(ssl, buffer, BUFFER_SIZE);
        if (n <= 0) {
            if (SSL_get_error(ssl, n) == SSL_ERROR_SYSCALL) {
                perror("read");
            } else {
                fprintf(stderr, "SSL read error\n");
            }
            break;
        }

        printf("Received: %s", buffer);
    }

    close(sd);
    SSL_free(ssl);
    SSL_CTX_free(ctx);
    return 0;
}