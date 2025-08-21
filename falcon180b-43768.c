//Falcon-180B DATASET v1.0 Category: Building a IMAP Client ; Style: protected
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <unistd.h>
#include <sys/socket.h>
#include <arpa/inet.h>
#include <openssl/ssl.h>
#include <openssl/err.h>

#define BUF_SIZE 1024

SSL_CTX *ssl_ctx;
SSL *ssl;

void imap_login(int sock) {
    char buf[BUF_SIZE];
    char *user = "username";
    char *pass = "password";

    snprintf(buf, BUF_SIZE, "LOGIN %s\r\n", user);
    send(sock, buf, strlen(buf), 0);

    SSL_write(ssl, buf, strlen(buf));

    while (SSL_read(ssl, buf, BUF_SIZE) > 0) {
        if (strstr(buf, "OK")) {
            break;
        }
    }

    snprintf(buf, BUF_SIZE, "PASS %s\r\n", pass);
    send(sock, buf, strlen(buf), 0);

    SSL_write(ssl, buf, strlen(buf));

    while (SSL_read(ssl, buf, BUF_SIZE) > 0) {
        if (strstr(buf, "OK")) {
            break;
        }
    }
}

int main() {
    int sock;
    struct sockaddr_in server_addr;
    char hostname[100] = "imap.example.com";

    if ((sock = socket(AF_INET, SOCK_STREAM, 0)) == -1) {
        printf("Error creating socket\n");
        exit(1);
    }

    memset(&server_addr, 0, sizeof(server_addr));
    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(993);
    inet_pton(AF_INET, hostname, &server_addr.sin_addr);

    if (connect(sock, (struct sockaddr *)&server_addr, sizeof(server_addr)) == -1) {
        printf("Error connecting to server\n");
        exit(1);
    }

    SSL_library_init();
    OpenSSL_add_all_algorithms();
    ssl_ctx = SSL_CTX_new(SSLv23_client_method());
    ssl = SSL_new(ssl_ctx);
    SSL_set_fd(ssl, sock);

    if (SSL_connect(ssl)!= 1) {
        printf("Error connecting to server with SSL\n");
        exit(1);
    }

    imap_login(sock);

    // send IMAP commands here...

    close(sock);
    SSL_free(ssl);
    SSL_CTX_free(ssl_ctx);

    return 0;
}