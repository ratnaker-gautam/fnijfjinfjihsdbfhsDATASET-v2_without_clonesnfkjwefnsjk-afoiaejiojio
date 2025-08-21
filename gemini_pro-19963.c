//GEMINI-pro DATASET v1.0 Category: TCP/IP Programming ; Style: secure
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/socket.h>
#include <arpa/inet.h>
#include <openssl/ssl.h>
#include <openssl/err.h>

// Function to perform the SSL handshake.
int do_ssl_handshake(SSL *ssl) {
    int ret;
    SSL_set_connect_state(ssl);
    ret = SSL_connect(ssl);
    if (ret != 1) {
        ERR_print_errors_fp(stderr);
        return -1;
    }
    return 0;
}

int main() {
    int sock, ret;
    struct sockaddr_in addr;
    SSL_CTX *ctx;
    SSL *ssl;

    // Initialize the SSL library.
    SSL_library_init();

    // Create an SSL context.
    ctx = SSL_CTX_new(TLSv1_2_server_method());
    if (ctx == NULL) {
        ERR_print_errors_fp(stderr);
        return -1;
    }

    // Load the server certificate and private key.
    if (SSL_CTX_use_certificate_file(ctx, "server.crt", SSL_FILETYPE_PEM) <= 0) {
        ERR_print_errors_fp(stderr);
        return -1;
    }
    if (SSL_CTX_use_PrivateKey_file(ctx, "server.key", SSL_FILETYPE_PEM) <= 0) {
        ERR_print_errors_fp(stderr);
        return -1;
    }

    // Verify the client certificate.
    SSL_CTX_set_verify(ctx, SSL_VERIFY_PEER, NULL);
    SSL_CTX_set_verify_depth(ctx, 1);
    if (SSL_CTX_load_verify_locations(ctx, "ca.crt", NULL) <= 0) {
        ERR_print_errors_fp(stderr);
        return -1;
    }

    // Create a new SSL.
    ssl = SSL_new(ctx);
    if (ssl == NULL) {
        ERR_print_errors_fp(stderr);
        return -1;
    }

    // Create a socket.
    sock = socket(AF_INET, SOCK_STREAM, 0);
    if (sock < 0) {
        perror("socket");
        return -1;
    }

    // Set the socket address.
    addr.sin_family = AF_INET;
    addr.sin_port = htons(443);
    addr.sin_addr.s_addr = INADDR_ANY;

    // Bind the socket to the address.
    ret = bind(sock, (struct sockaddr *)&addr, sizeof(addr));
    if (ret < 0) {
        perror("bind");
        return -1;
    }

    // Listen for connections.
    ret = listen(sock, 5);
    if (ret < 0) {
        perror("listen");
        return -1;
    }

    // Accept a connection.
    int client_sock = accept(sock, NULL, NULL);
    if (client_sock < 0) {
        perror("accept");
        return -1;
    }

    // Associate the SSL with the socket.
    SSL_set_fd(ssl, client_sock);

    // Perform the SSL handshake.
    ret = do_ssl_handshake(ssl);
    if (ret < 0) {
        return -1;
    }

    // Read data from the client.
    char buf[1024];
    ret = SSL_read(ssl, buf, sizeof(buf));
    if (ret < 0) {
        ERR_print_errors_fp(stderr);
        return -1;
    }

    // Write data to the client.
    ret = SSL_write(ssl, "Hello, world!\n", strlen("Hello, world!\n"));
    if (ret < 0) {
        ERR_print_errors_fp(stderr);
        return -1;
    }

    // Close the SSL connection.
    SSL_shutdown(ssl);

    // Close the socket.
    close(sock);

    // Free the SSL.
    SSL_free(ssl);

    // Free the SSL context.
    SSL_CTX_free(ctx);

    return 0;
}