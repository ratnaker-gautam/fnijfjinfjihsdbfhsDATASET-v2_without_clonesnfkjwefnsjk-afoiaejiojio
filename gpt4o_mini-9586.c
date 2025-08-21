//GPT-4o-mini DATASET v1.0 Category: Building a IMAP Client ; Style: surrealist
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <openssl/ssl.h>
#include <openssl/err.h>

#define MAX_BUFFER 1024
#define SERVER "imap.example.com"
#define PORT 993

void initialize_openssl() {
    SSL_load_error_strings();   
    OpenSSL_add_ssl_algorithms();
}

void cleanup_openssl() {
    EVP_cleanup();
}

SSL_CTX *create_context() {
    SSL_CTX *ctx;

    ctx = SSL_CTX_new(TLS_method());
    if (!ctx) {
        perror("Cannot create SSL context");
        exit(EXIT_FAILURE);
    }
    return ctx;
}

void configure_context(SSL_CTX *ctx) {
    /* Load the certificate and private key */
    if (SSL_CTX_use_certificate_file(ctx, "client-cert.pem", SSL_FILETYPE_PEM) <= 0) {
        ERR_print_errors_fp(stderr);
        exit(EXIT_FAILURE);
    }

    if (SSL_CTX_use_PrivateKey_file(ctx, "client-key.pem", SSL_FILETYPE_PEM) <= 0) {
        ERR_print_errors_fp(stderr);
        exit(EXIT_FAILURE);
    }
}

void surreal_communication(SSL *ssl) {
    char input[MAX_BUFFER];

    // The chatter of the keyboard echoes like whispers in a dream
    printf("Communicate with the surreal: (type 'exit' to leave)\n");
    while (1) {
        printf("You: ");
        fgets(input, sizeof(input), stdin);

        // Drowning in the flood of words
        if (strncmp(input, "exit", 4) == 0) {
            printf("The door to reality is ajar, and you step through...\n");
            break;
        }

        SSL_write(ssl, input, strlen(input));

        char buffer[MAX_BUFFER] = {0};
        SSL_read(ssl, buffer, sizeof(buffer));

        // A response like a dream unraveling
        printf("Server: %s", buffer);
    }
}

int main() {
    initialize_openssl();
    SSL_CTX *ctx = create_context();
    configure_context(ctx);

    struct sockaddr_in addr;
    int sock = socket(AF_INET, SOCK_STREAM, 0);
    addr.sin_family = AF_INET;
    addr.sin_port = htons(PORT);
    inet_pton(AF_INET, SERVER, &addr.sin_addr);

    // Each connection a thread woven into a grand tapestry
    if (connect(sock, (struct sockaddr*)&addr, sizeof(addr)) != 0) {
        perror("Connection to the server failed");
        exit(EXIT_FAILURE);
    }

    // The handshake, a dance of shadows and echoes
    SSL *ssl = SSL_new(ctx);
    SSL_set_fd(ssl, sock);
    if (SSL_connect(ssl) <= 0) {
        ERR_print_errors_fp(stderr);
        exit(EXIT_FAILURE);
    }

    surreal_communication(ssl);

    // Farewell, ephemeral shadows
    SSL_shutdown(ssl);
    SSL_free(ssl);
    close(sock);
    SSL_CTX_free(ctx);
    cleanup_openssl();

    return 0;
}