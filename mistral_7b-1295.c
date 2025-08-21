//MISTRAL-7B DATASET v1.0 Category: Building a HTTP Client ; Style: surrealist
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <string.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <netdb.h>
#include <openssl/ssl.h>
#include <openssl/err.h>

#define MAX_BUFFER_SIZE 1024

void die(const char *msg) {
    perror(msg);
    exit(1);
}

SSL_CTX *create_ssl_context() {
    const SSL_METHOD *method;
    SSL_CTX *ctx;

    method = TLS_server_method();
    if (!method) die("Could not open SSL library.");

    ctx = SSL_CTX_new(method);
    if (!ctx) die("Could not allocate SSL context.");

    SSL_CTX_set_ecdh_auto(ctx, 1);
    return ctx;
}

int main() {
    int sockfd;
    struct sockaddr_in serv_addr;
    struct hostent *server;

    SSL_CTX *ctx;
    SSL *ssl;

    char buffer[MAX_BUFFER_SIZE];
    char request[MAX_BUFFER_SIZE];

    ctx = create_ssl_context();

    memset(&serv_addr, 0, sizeof(serv_addr));
    serv_addr.sin_family = AF_INET;
    serv_addr.sin_port = htons(80);

    server = gethostbyname("www.example.com");
    if (!server) die("Could not resolve hostname.");

    sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd < 0) die("Could not create socket.");

    if (connect(sockfd, (struct sockaddr *)&serv_addr, sizeof(serv_addr)) < 0)
        die("Could not connect to server.");

    ssl = SSL_new(ctx);
    SSL_set_fd(ssl, sockfd);

    SSL_connect(ssl);

    snprintf(request, MAX_BUFFER_SIZE,
             "GET / HTTP/1.1\r\n"
             "Host: %s\r\n"
             "User-Agent: Surrealist HTTP Client\r\n"
             "Accept: */*\r\n"
             "Connection: keep-alive\r\n\r\n",
             inet_ntoa(serv_addr.sin_addr));

    SSL_write(ssl, request, strlen(request));

    int read_size;
    while ((read_size = SSL_read(ssl, buffer, MAX_BUFFER_SIZE)) > 0) {
        write(STDOUT_FILENO, buffer, read_size);
    }

    SSL_shutdown(ssl);
    SSL_free(ssl);

    close(sockfd);
    SSL_CTX_free(ctx);

    return 0;
}

#undef MAX_BUFFER_SIZE