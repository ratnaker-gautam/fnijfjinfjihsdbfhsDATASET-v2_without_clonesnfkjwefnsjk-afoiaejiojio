//Falcon-180B DATASET v1.0 Category: Building a IMAP Client ; Style: Cryptic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <openssl/ssl.h>
#include <openssl/err.h>
#include <openssl/bio.h>

#define BUF_SIZE 1024

int main(int argc, char *argv[]) {
    SSL_CTX *ctx;
    SSL *ssl;
    BIO *bio;
    char hostname[1024];
    int sockfd;
    struct sockaddr_in server_addr;
    char buffer[BUF_SIZE];
    int n;

    SSL_library_init();
    SSL_load_error_strings();
    ctx = SSL_CTX_new(SSLv23_client_method());

    if (ctx == NULL) {
        fprintf(stderr, "Failed to create SSL_CTX\n");
        exit(1);
    }

    bio = BIO_new_socket(sockfd, BIO_NOCLOSE);
    SSL_set_bio(ssl, bio, bio);
    SSL_connect(ssl);

    if (SSL_get_verify_result(ssl)!= X509_V_OK) {
        fprintf(stderr, "SSL verify failed\n");
        exit(1);
    }

    printf("Connected to server: %s\n", hostname);

    while (fgets(buffer, BUF_SIZE, stdin)!= NULL) {
        if (buffer[0] == '.' && buffer[1] == 'q') {
            break;
        }

        n = SSL_write(ssl, buffer, strlen(buffer));
        if (n <= 0) {
            fprintf(stderr, "SSL_write failed\n");
            exit(1);
        }
    }

    SSL_shutdown(ssl);
    SSL_free(ssl);
    SSL_CTX_free(ctx);

    close(sockfd);
    return 0;
}