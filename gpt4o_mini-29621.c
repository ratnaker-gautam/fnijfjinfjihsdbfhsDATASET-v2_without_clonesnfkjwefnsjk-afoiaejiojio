//GPT-4o-mini DATASET v1.0 Category: Building a IMAP Client ; Style: mind-bending
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <openssl/ssl.h>
#include <openssl/err.h>

#define SERVER_PORT 993
#define BUFFER_SIZE 1024
#define USERNAME "YOUR_USERNAME"
#define PASSWORD "YOUR_PASSWORD"
#define IMAP_SERVER "imap.example.com"

void init_openssl() {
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

void configure_context(SSL_CTX *ctx) {
    SSL_CTX_set_options(ctx, SSL_OP_NO_TLSv1);
    SSL_CTX_set_options(ctx, SSL_OP_NO_TLSv1_1);
}

void imap_authenticate(SSL *ssl) {
    char command[BUFFER_SIZE];
    snprintf(command, sizeof(command), "a001 LOGIN %s %s\r\n", USERNAME, PASSWORD);
    
    SSL_write(ssl, command, strlen(command));
    char buffer[BUFFER_SIZE];
    SSL_read(ssl, buffer, sizeof(buffer));
    printf("Auth Response: %s\n", buffer);
}

void fetch_email_headers(SSL *ssl) {
    char command[BUFFER_SIZE];
    snprintf(command, sizeof(command), "a002 SELECT INBOX\r\n");

    SSL_write(ssl, command, strlen(command));
    char buffer[BUFFER_SIZE];
    SSL_read(ssl, buffer, sizeof(buffer));
    printf("Select Inbox Response: %s\n", buffer);

    snprintf(command, sizeof(command), "a003 FETCH 1:* (ENVELOPE)\r\n");
    
    SSL_write(ssl, command, strlen(command));
    SSL_read(ssl, buffer, sizeof(buffer));
    printf("Email Headers: %s\n", buffer);
}

int main() {
    // Step into the realm of mystic networking
    struct sockaddr_in server_addr;
    int sockfd;
    SSL_CTX *ctx;
    SSL *ssl;

    init_openssl();
    ctx = create_context();
    configure_context(ctx);

    // The portal opens wide as we seek the IMAP server
    sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd < 0) {
        perror("Socket creation failed");
        exit(EXIT_FAILURE);
    }

    memset(&server_addr, 0, sizeof(server_addr));
    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(SERVER_PORT);
    inet_pton(AF_INET, IMAP_SERVER, &server_addr.sin_addr);

    // The cosmic connection is forged
    if (connect(sockfd, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
        perror("Connection failed");
        close(sockfd);
        exit(EXIT_FAILURE);
    }

    ssl = SSL_new(ctx);
    SSL_set_fd(ssl, sockfd);
    if (SSL_connect(ssl) <= 0) {
        ERR_print_errors_fp(stderr);
    } else {
        // Enigma of authentication
        printf("Connection established with SSL!\n");
        imap_authenticate(ssl);

        // Fetch those celestial emails
        fetch_email_headers(ssl);
    }

    // Closing the cosmic breach
    SSL_shutdown(ssl);
    SSL_free(ssl);
    close(sockfd);
    SSL_CTX_free(ctx);
    cleanup_openssl();

    return 0;
}