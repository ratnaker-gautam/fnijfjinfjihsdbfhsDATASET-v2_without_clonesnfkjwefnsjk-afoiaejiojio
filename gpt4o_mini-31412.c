//GPT-4o-mini DATASET v1.0 Category: Building a POP3 Client ; Style: brave
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>
#include <netinet/in.h>
#include <openssl/ssl.h>
#include <openssl/err.h>

#define BUFFER_SIZE 1024
#define POP3_PORT 995 // Default POP3 port for SSL
#define SERVER "pop.yourdomain.com" // Replace with your POP3 server
#define USERNAME "your_email@example.com" // Replace with your email
#define PASSWORD "your_password" // Beware of hardcoding passwords

void show_error(const char *msg) {
    perror(msg);
    exit(EXIT_FAILURE);
}

void send_command(SSL *ssl, const char *command) {
    SSL_write(ssl, command, strlen(command));
    char buffer[BUFFER_SIZE];
    memset(buffer, 0, BUFFER_SIZE);
    SSL_read(ssl, buffer, BUFFER_SIZE - 1);
    printf("POP3 Server: %s", buffer);
}

void initialize_ssl() {
    SSL_load_error_strings();
    OpenSSL_add_ssl_algorithms();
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

SSL *create_ssl(SSL_CTX *ctx, int sock) {
    SSL *ssl;
    ssl = SSL_new(ctx);
    SSL_set_fd(ssl, sock);
    return ssl;
}

int main() {
    struct sockaddr_in server_addr;
    int sock;
    SSL_CTX *ctx;
    SSL *ssl;

    // Initialize SSL
    initialize_ssl();
    ctx = create_context();

    // Create socket
    sock = socket(AF_INET, SOCK_STREAM, 0);
    if (sock < 0) {
        show_error("Socket creation failed");
    }

    // Set server address
    memset(&server_addr, 0, sizeof(server_addr));
    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(POP3_PORT);
    server_addr.sin_addr.s_addr = inet_addr("192.0.2.123"); // Replace with IP or use gethostbyname

    // Connect to server
    if (connect(sock, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
        show_error("Connection failed");
    }

    // Create and set up SSL
    ssl = create_ssl(ctx, sock);
    if (SSL_connect(ssl) <= 0) {
        ERR_print_errors_fp(stderr);
        close(sock);
        SSL_CTX_free(ctx);
        exit(EXIT_FAILURE);
    }

    // Send the USER command
    char command[BUFFER_SIZE];
    snprintf(command, BUFFER_SIZE, "USER %s\r\n", USERNAME);
    send_command(ssl, command);

    // Send the PASS command
    snprintf(command, BUFFER_SIZE, "PASS %s\r\n", PASSWORD);
    send_command(ssl, command);

    // Send the LIST command
    snprintf(command, BUFFER_SIZE, "LIST\r\n");
    send_command(ssl, command);

    // Optional: Fetch single email. Assuming you know the message number.
    snprintf(command, BUFFER_SIZE, "RETR 1\r\n"); // Retrieve the first email
    send_command(ssl, command);

    // Send the QUIT command
    snprintf(command, BUFFER_SIZE, "QUIT\r\n");
    send_command(ssl, command);

    // Cleanup SSL
    SSL_free(ssl);
    close(sock);
    SSL_CTX_free(ctx);
    EVP_cleanup();

    return 0;
}