//MISTRAL-7B DATASET v1.0 Category: Socket programming ; Style: secure
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <openssl/ssl.h>
#include <openssl/err.h>

#define PORT 12345
#define MAX_DATA_LENGTH 1024

int main() {
    int master_fd, client_fd, opt = 1;
    int addrlen, data_len;
    struct sockaddr_in server_addr, client_addr;
    SSL *ssl;
    SSL_CTX *ctx;
    char *server_response = "Hello from the server!";
    char client_message[MAX_DATA_LENGTH];
    char server_message[MAX_DATA_LENGTH];

    master_fd = socket(AF_INET, SOCK_STREAM, 0);
    setsockopt(master_fd, SOL_SOCKET, SO_REUSEADDR, &opt, sizeof(opt));
    memset(&server_addr, 0, sizeof(server_addr));
    server_addr.sin_family = AF_INET;
    server_addr.sin_addr.s_addr = INADDR_ANY;
    server_addr.sin_port = htons(PORT);

    bind(master_fd, (struct sockaddr *)&server_addr, sizeof(server_addr));
    listen(master_fd, 1);
    addrlen = sizeof(client_addr);

    client_fd = accept(master_fd, (struct sockaddr *)&client_addr, &addrlen);
    printf("Accepted connection from %s:%d\n", inet_ntoa(client_addr.sin_addr), ntohs(client_addr.sin_port));

    SSL_library_init();
    OpenSSL_add_all_algorithms();
    SSL_load_error_strings();
    ctx = SSL_CTX_new(TLSv1_2_client_method());
    SSL_CTX_set_ecdh_auto(ctx, 1);

    ssl = SSL_new(ctx);
    SSL_set_fd(ssl, client_fd);

    if (SSL_connect(ssl) <= 0) {
        ERR_print_errors_fp(stderr);
        exit(EXIT_FAILURE);
    }

    data_len = SSL_read(ssl, server_message, MAX_DATA_LENGTH);
    if (data_len <= 0) {
        ERR_print_errors_fp(stderr);
        exit(EXIT_FAILURE);
    }

    printf("Received message from server: %s\n", server_message);

    data_len = SSL_write(ssl, server_response, strlen(server_response));
    if (data_len <= 0) {
        ERR_print_errors_fp(stderr);
        exit(EXIT_FAILURE);
    }

    SSL_shutdown(ssl);
    SSL_free(ssl);
    SSL_CTX_free(ctx);
    close(client_fd);
    close(master_fd);

    return EXIT_SUCCESS;
}