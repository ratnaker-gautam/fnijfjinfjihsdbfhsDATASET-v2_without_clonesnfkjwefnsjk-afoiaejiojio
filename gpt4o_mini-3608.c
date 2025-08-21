//GPT-4o-mini DATASET v1.0 Category: Building a IMAP Client ; Style: retro
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <openssl/ssl.h>
#include <openssl/err.h>
#include <arpa/inet.h>

#define IMAP_PORT 993
#define BUFFER_SIZE 1024

void initialize_openssl() {
    SSL_load_error_strings();
    OpenSSL_add_ssl_algorithms();
}

void cleanup_openssl() {
    EVP_cleanup();
}

SSL_CTX *create_context() {
    const SSL_METHOD *method;
    SSL_CTX *ctx;

    method = SSLv23_client_method();
    ctx = SSL_CTX_new(method);
    
    if (!ctx) {
        perror("Unable to create SSL context");
        ERR_print_errors_fp(stderr);
        exit(EXIT_FAILURE);
    }

    return ctx;
}

void connect_to_imap_server(const char *host, SSL_CTX *ctx) {
    int sock;
    struct sockaddr_in server_addr;
    SSL *ssl;
    char buffer[BUFFER_SIZE];

    // Create socket
    sock = socket(AF_INET, SOCK_STREAM, 0);
    if (sock < 0) {
        perror("Socket creation failed");
        exit(EXIT_FAILURE);
    }

    // Configure server address structure
    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(IMAP_PORT);
    inet_pton(AF_INET, host, &server_addr.sin_addr);

    // Connect to server
    if (connect(sock, (struct sockaddr*)&server_addr, sizeof(server_addr)) < 0) {
        perror("Connection failed");
        close(sock);
        exit(EXIT_FAILURE);
    }

    // Initialize SSL
    ssl = SSL_new(ctx);
    SSL_set_fd(ssl, sock);
    
    if (SSL_connect(ssl) <= 0) {
        ERR_print_errors_fp(stderr);
    } else {
        printf("Connected to IMAP server: %s\n", host);
        // Send CAPABILITY command
        SSL_write(ssl, "a001 CAPABILITY\r\n", strlen("a001 CAPABILITY\r\n"));
        SSL_read(ssl, buffer, sizeof(buffer)-1);
        printf("CAPABILITY Response: %s", buffer);
        
        // Example: Listing mailboxes (LIST command can be used)
        SSL_write(ssl, "a002 LIST \"\" \"*\"\r\n", strlen("a002 LIST \"\" \"*\"\r\n"));
        SSL_read(ssl, buffer, sizeof(buffer)-1);
        printf("LIST Output: %s", buffer);
        
        // Close the SSL and socket
        SSL_shutdown(ssl);
        SSL_free(ssl);
    }

    close(sock);
}

int main(int argc, char *argv[]) {
    if (argc != 2) {
        fprintf(stderr, "Usage: %s <IMAP server>\n", argv[0]);
        exit(EXIT_FAILURE);
    }

    const char *host = argv[1];

    initialize_openssl();
    SSL_CTX *ctx = create_context();
    
    connect_to_imap_server(host, ctx);

    SSL_CTX_free(ctx);
    cleanup_openssl();
    
    return EXIT_SUCCESS;
}