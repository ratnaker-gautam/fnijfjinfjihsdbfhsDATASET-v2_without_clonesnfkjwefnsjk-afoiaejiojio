//GPT-4o-mini DATASET v1.0 Category: Building a POP3 Client ; Style: secure
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>
#include <netinet/in.h>
#include <openssl/ssl.h>
#include <openssl/err.h>

#define SERVER "pop3.example.com"
#define PORT 995
#define BUFFER_SIZE 1024

void handle_errors(const char *message) {
    perror(message);
    exit(EXIT_FAILURE);
}

SSL_CTX *initialize_ssl_context() {
    SSL_CTX *ctx;
    SSL_load_error_strings();
    OpenSSL_add_ssl_algorithms();

    ctx = SSL_CTX_new(SSLv23_client_method());
    if (!ctx) {
        ERR_print_errors_fp(stderr);
        exit(EXIT_FAILURE);
    }
    return ctx;
}

void connect_to_server(SSL *ssl, const char *hostname) {
    struct sockaddr_in server_addr;
    int sock;

    if ((sock = socket(AF_INET, SOCK_STREAM, 0)) < 0) {
        handle_errors("Socket creation failed");
    }

    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(PORT);
    
    if (inet_pton(AF_INET, hostname, &server_addr.sin_addr) <= 0) {
        close(sock);
        handle_errors("Invalid address / Address not supported");
    }

    if (connect(sock, (struct sockaddr *)&server_addr, sizeof(server_addr)) != 0) {
        close(sock);
        handle_errors("Connection to the server failed");
    }

    SSL_set_fd(ssl, sock);
    if (SSL_connect(ssl) <= 0) {
        ERR_print_errors_fp(stderr);
        close(sock);
        exit(EXIT_FAILURE);
    }
}

void send_command(SSL *ssl, const char *command, char *response) {
    SSL_write(ssl, command, strlen(command));
    SSL_write(ssl, "\r\n", 2);
    SSL_read(ssl, response, BUFFER_SIZE);
}

void fetch_emails(SSL *ssl) {
    char response[BUFFER_SIZE];

    // Authenticate the user
    send_command(ssl, "USER your_username", response);
    printf("%s", response);

    send_command(ssl, "PASS your_password", response);
    printf("%s", response);

    // List the emails
    send_command(ssl, "LIST", response);
    printf("%s", response);

    // Retrieve the first email
    send_command(ssl, "RETR 1", response);
    printf("%s", response);

    // Close the session
    send_command(ssl, "QUIT", response);
    printf("%s", response);
}

int main(int argc, char *argv[]) {
    if (argc != 2) {
        fprintf(stderr, "Usage: %s <hostname>\n", argv[0]);
        exit(EXIT_FAILURE);
    }

    const char *hostname = argv[1];
    
    SSL_CTX *ctx = initialize_ssl_context();
    SSL *ssl = SSL_new(ctx);
    
    connect_to_server(ssl, hostname);

    printf("Connected to the POP3 server at %s\n", hostname);
    
    fetch_emails(ssl);

    SSL_shutdown(ssl);
    SSL_free(ssl);
    close(SSL_get_fd(ssl));
    SSL_CTX_free(ctx);
    EVP_cleanup();

    return EXIT_SUCCESS;
}