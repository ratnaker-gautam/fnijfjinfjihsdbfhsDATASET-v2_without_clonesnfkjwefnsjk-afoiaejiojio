//Falcon-180B DATASET v1.0 Category: Building a IMAP Client ; Style: surprised
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <time.h>
#include <sys/socket.h>
#include <arpa/inet.h>
#include <netdb.h>
#include <openssl/ssl.h>
#include <openssl/err.h>

int main(int argc, char *argv[]) {
    SSL_CTX *ctx;
    SSL *ssl;
    BIO *bio;
    struct hostent *host;
    int sock;
    char *server, *username, *password;
    const char *capath = "/etc/ssl/certs";
    const char *cafile = "/etc/ssl/certs/ca-certificates.crt";
    const char *certfile = "/etc/ssl/certs/imap.example.com.crt";
    const char *keyfile = "/etc/ssl/private/imap.example.com.key";

    if (argc!= 7) {
        fprintf(stderr, "Usage: %s <server> <username> <password> <capath> <cafile> <certfile>\n", argv[0]);
        exit(1);
    }

    server = argv[1];
    username = argv[2];
    password = argv[3];

    capath = argv[4];
    cafile = argv[5];
    certfile = argv[6];

    SSL_load_error_strings();
    SSL_library_init();

    ctx = SSL_CTX_new(SSLv23_client_method());
    if (!ctx) {
        ERR_print_errors_fp(stderr);
        exit(1);
    }

    if (!SSL_CTX_load_verify_locations(ctx, cafile, capath)) {
        ERR_print_errors_fp(stderr);
        exit(1);
    }

    SSL_CTX_set_default_verify_paths(ctx);

    if (SSL_CTX_use_certificate_file(ctx, certfile, SSL_FILETYPE_PEM) <= 0) {
        ERR_print_errors_fp(stderr);
        exit(1);
    }

    if (SSL_CTX_use_PrivateKey_file(ctx, keyfile, SSL_FILETYPE_PEM) <= 0) {
        ERR_print_errors_fp(stderr);
        exit(1);
    }

    if (!SSL_CTX_check_private_key(ctx)) {
        ERR_print_errors_fp(stderr);
        exit(1);
    }

    bio = BIO_new_socket(sock, BIO_NOCLOSE);
    SSL_set_bio(ssl, bio, bio);

    if (SSL_connect(ssl) <= 0) {
        ERR_print_errors_fp(stderr);
        exit(1);
    }

    fprintf(stdout, "Connected to %s\n", server);

    while (1) {
        char buffer[1024];
        int bytes;

        printf("Enter command: ");
        fgets(buffer, sizeof(buffer), stdin);

        if (strcasecmp(buffer, "quit") == 0) {
            break;
        }

        bytes = SSL_write(ssl, buffer, strlen(buffer));
        if (bytes <= 0) {
            ERR_print_errors_fp(stderr);
            exit(1);
        }

        bytes = SSL_read(ssl, buffer, sizeof(buffer));
        if (bytes <= 0) {
            ERR_print_errors_fp(stderr);
            exit(1);
        }

        fprintf(stdout, "Received: %s", buffer);
    }

    SSL_free(ssl);
    SSL_CTX_free(ctx);
    close(sock);

    return 0;
}