//Falcon-180B DATASET v1.0 Category: Building a IMAP Client ; Style: secure
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <errno.h>
#include <sys/socket.h>
#include <arpa/inet.h>
#include <openssl/ssl.h>
#include <openssl/err.h>

#define BUF_SIZE 1024
#define SERVER_PORT 993
#define SERVER_NAME "imap.example.com"
#define USERNAME "user@example.com"
#define PASSWORD "password"

SSL_CTX *ssl_ctx = NULL;
SSL *ssl = NULL;

int main() {
    int sd, ret;
    struct sockaddr_in server_addr;
    char buffer[BUF_SIZE];
    char *response;

    SSL_library_init();
    SSL_load_error_strings();
    ssl_ctx = SSL_CTX_new(SSLv23_client_method());
    if (ssl_ctx == NULL) {
        printf("Error creating SSL context\n");
        exit(1);
    }

    ret = SSL_CTX_load_verify_locations(ssl_ctx, NULL, "/etc/ssl/certs/");
    if (ret!= 1) {
        printf("Error loading trusted certificates\n");
        exit(1);
    }

    sd = socket(AF_INET, SOCK_STREAM, 0);
    if (sd == -1) {
        printf("Error creating socket\n");
        exit(1);
    }

    memset(&server_addr, 0, sizeof(server_addr));
    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(SERVER_PORT);
    inet_pton(AF_INET, SERVER_NAME, &server_addr.sin_addr);

    ret = SSL_set_fd(ssl, sd);
    if (ret!= 1) {
        printf("Error setting SSL context\n");
        exit(1);
    }

    ret = SSL_connect(ssl);
    if (ret!= 1) {
        printf("Error connecting to server\n");
        exit(1);
    }

    printf("Connected to server\n");

    send(sd, USERNAME, strlen(USERNAME), 0);
    send(sd, "\r\n", 2, 0);

    response = recv(sd, buffer, BUF_SIZE, 0);
    if (response == NULL) {
        printf("Error receiving response\n");
        exit(1);
    }

    printf("Server response: %s\n", response);

    send(sd, PASSWORD, strlen(PASSWORD), 0);
    send(sd, "\r\n", 2, 0);

    response = recv(sd, buffer, BUF_SIZE, 0);
    if (response == NULL) {
        printf("Error receiving response\n");
        exit(1);
    }

    printf("Server response: %s\n", response);

    SSL_shutdown(ssl);
    SSL_free(ssl);
    SSL_CTX_free(ssl_ctx);
    close(sd);

    return 0;
}