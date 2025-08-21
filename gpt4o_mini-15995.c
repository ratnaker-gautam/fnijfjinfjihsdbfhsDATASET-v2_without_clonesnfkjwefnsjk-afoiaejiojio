//GPT-4o-mini DATASET v1.0 Category: Email Client ; Style: realistic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>
#include <openssl/ssl.h>
#include <openssl/err.h>

#define BUFFER_SIZE 4096

// Function to handle SSL errors
void handle_ssl_error() {
    ERR_print_errors_fp(stderr);
    abort();
}

// Function to initialize SSL
SSL_CTX *initialize_ssl() {
    SSL_load_error_strings();
    OpenSSL_add_ssl_algorithms();

    SSL_CTX *ctx = SSL_CTX_new(TLS_client_method());
    if (!ctx) {
        handle_ssl_error();
    }
    
    return ctx;
}

// Function to create a POP3 connection
SSL *create_pop3_connection(const char *hostname, int port, SSL_CTX *ctx) {
    int sock;
    struct sockaddr_in server_addr;

    sock = socket(AF_INET, SOCK_STREAM, 0);
    if (sock < 0) {
        perror("Unable to create socket");
        exit(EXIT_FAILURE);
    }

    memset(&server_addr, 0, sizeof(server_addr));
    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(port);
    inet_pton(AF_INET, hostname, &server_addr.sin_addr);

    if (connect(sock, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
        perror("Unable to connect to server");
        close(sock);
        exit(EXIT_FAILURE);
    }

    SSL *ssl = SSL_new(ctx);
    SSL_set_fd(ssl, sock);
    if (SSL_connect(ssl) <= 0) {
        handle_ssl_error();
    }

    return ssl;
}

// Function to send a command to the POP3 server
void send_command(SSL *ssl, const char *cmd) {
    SSL_write(ssl, cmd, strlen(cmd));
    SSL_write(ssl, "\r\n", 2);
}

// Function to read server response
void read_response(SSL *ssl, char *response, size_t size) {
    SSL_read(ssl, response, size);
    printf("%s\n", response);
}

// Main function
int main() {
    const char *hostname = "pop.your_email_provider.com"; // Replace with your mail server
    const int port = 995; // POP3 over SSL port
    const char *username = "your_email@example.com"; // Replace with your email
    const char *password = "your_password"; // Replace with your password

    // Initialize SSL
    SSL_CTX *ctx = initialize_ssl();

    // Create a connection to the POP3 server
    SSL *ssl = create_pop3_connection(hostname, port, ctx);
    
    char response[BUFFER_SIZE];

    // Read server greeting
    read_response(ssl, response, BUFFER_SIZE);

    // Send USER command
    char user_cmd[BUFFER_SIZE];
    snprintf(user_cmd, sizeof(user_cmd), "USER %s", username);
    send_command(ssl, user_cmd);
    read_response(ssl, response, BUFFER_SIZE);

    // Send PASS command
    char pass_cmd[BUFFER_SIZE];
    snprintf(pass_cmd, sizeof(pass_cmd), "PASS %s", password);
    send_command(ssl, pass_cmd);
    read_response(ssl, response, BUFFER_SIZE);

    // Send LIST command to retrieve email list
    send_command(ssl, "LIST");
    read_response(ssl, response, BUFFER_SIZE);
    
    // Send QUIT command to log out
    send_command(ssl, "QUIT");
    read_response(ssl, response, BUFFER_SIZE);

    // Clean up
    SSL_shutdown(ssl);
    SSL_free(ssl);
    close(SSL_get_fd(ssl));
    SSL_CTX_free(ctx);
    EVP_cleanup();

    return 0;
}