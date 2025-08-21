//Falcon-180B DATASET v1.0 Category: Building a IMAP Client ; Style: optimized
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <fcntl.h>
#include <sys/socket.h>
#include <sys/time.h>
#include <arpa/inet.h>
#include <unistd.h>
#include <openssl/ssl.h>
#include <openssl/err.h>

char *server = "imap.gmail.com";
char *username = "your_username";
char *password = "your_password";
char *mailbox = "INBOX";
int port = 993;

int main() {
    SSL_library_init();
    SSL_CTX *ctx = SSL_CTX_new(SSLv23_client_method());
    SSL *ssl = SSL_new(ctx);
    SSL_set_fd(ssl, 0);
    SSL_set_mode(ssl, SSL_MODE_AUTO_RETRY);
    SSL_connect(ssl);

    int sock = socket(AF_INET, SOCK_STREAM, 0);
    struct sockaddr_in addr;
    addr.sin_family = AF_INET;
    addr.sin_port = htons(port);
    addr.sin_addr.s_addr = inet_addr(server);
    connect(sock, (struct sockaddr *)&addr, sizeof(addr));

    char buffer[1024];
    snprintf(buffer, sizeof(buffer), "LOGIN %s\r\n", username);
    send(sock, buffer, strlen(buffer), 0);
    char response[1024];
    recv(sock, response, sizeof(response), 0);
    if (strncmp(response, "OK", 2)!= 0) {
        printf("Login failed\n");
        return 1;
    }

    snprintf(buffer, sizeof(buffer), "SELECT %s\r\n", mailbox);
    send(sock, buffer, strlen(buffer), 0);
    recv(sock, response, sizeof(response), 0);
    if (strncmp(response, "OK", 2)!= 0) {
        printf("Select failed\n");
        return 1;
    }

    char *search_criteria = "ALL";
    snprintf(buffer, sizeof(buffer), "SEARCH ALL\r\n");
    send(sock, buffer, strlen(buffer), 0);
    recv(sock, response, sizeof(response), 0);
    if (strncmp(response, "OK", 2)!= 0) {
        printf("Search failed\n");
        return 1;
    }

    SSL_shutdown(ssl);
    SSL_free(ssl);
    SSL_CTX_free(ctx);
    close(sock);

    return 0;
}