//GPT-4o-mini DATASET v1.0 Category: Building a IMAP Client ; Style: futuristic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <openssl/ssl.h>
#include <openssl/err.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define PORT 993
#define BUFFER_SIZE 1024

// Function prototypes
void initialize_openssl();
SSL_CTX *create_context();
void configure_context(SSL_CTX *ctx);
int connect_to_server(const char *hostname);
void process_imap(SSL *ssl);
void cleanup(SSL_CTX *ctx);

int main(int argc, char **argv) {
    if (argc != 3) {
        fprintf(stderr, "Usage: %s <hostname> <username>\n", argv[0]);
        return EXIT_FAILURE;
    }

    const char *hostname = argv[1];
    const char *username = argv[2];

    initialize_openssl();
    SSL_CTX *ctx = create_context();
    int sock = connect_to_server(hostname);

    // Establish SSL connection
    SSL *ssl = SSL_new(ctx);
    SSL_set_fd(ssl, sock);
    if (SSL_connect(ssl) <= 0) {
        ERR_print_errors_fp(stderr);
        close(sock);
        cleanup(ctx);
        return EXIT_FAILURE;
    }

    // Interact with the IMAP server
    process_imap(ssl);

    SSL_shutdown(ssl);
    SSL_free(ssl);
    close(sock);
    cleanup(ctx);
    return EXIT_SUCCESS;
}

void initialize_openssl() {
    SSL_library_init();
    OpenSSL_add_all_algorithms();
    ERR_load_crypto_strings();
    ERR_load_SSL_strings();
}

SSL_CTX *create_context() {
    const SSL_METHOD *method;
    SSL_CTX *ctx;

    method = SSLv23_client_method();
    ctx = SSL_CTX_new(method);
    if (!ctx) {
        ERR_print_errors_fp(stderr);
        exit(EXIT_FAILURE);
    }
    return ctx;
}

void configure_context(SSL_CTX *ctx) {
    // Configure SSL context (if needed)
}

int connect_to_server(const char *hostname) {
    struct sockaddr_in server_addr;
    int sock;

    sock = socket(AF_INET, SOCK_STREAM, 0);
    if (sock < 0) {
        perror("Unable to create socket");
        exit(EXIT_FAILURE);
    }

    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(PORT);
    server_addr.sin_addr.s_addr = inet_addr(hostname);

    if (connect(sock, (struct sockaddr*)&server_addr, sizeof(server_addr)) < 0) {
        perror("Connection Failed");
        close(sock);
        exit(EXIT_FAILURE);
    }
    return sock;
}

void process_imap(SSL *ssl) {
    char buffer[BUFFER_SIZE];
    char command[BUFFER_SIZE];

    // Send login command
    snprintf(command, sizeof(command), "A001 LOGIN your-email@example.com yourpassword\r\n");
    SSL_write(ssl, command, strlen(command));
    SSL_read(ssl, buffer, sizeof(buffer));    
    printf("Response: %s", buffer);

    // Send list command to retrieve mailboxes
    snprintf(command, sizeof(command), "A002 LIST \"\" \"*\"\r\n");
    SSL_write(ssl, command, strlen(command));
    SSL_read(ssl, buffer, sizeof(buffer));    
    printf("Mailboxes:\n%s", buffer);

    // Log out of the server
    snprintf(command, sizeof(command), "A003 LOGOUT\r\n");
    SSL_write(ssl, command, strlen(command));
    SSL_read(ssl, buffer, sizeof(buffer));
    printf("Response: %s", buffer);
}

void cleanup(SSL_CTX *ctx) {
    SSL_CTX_free(ctx);
    EVP_cleanup();
}