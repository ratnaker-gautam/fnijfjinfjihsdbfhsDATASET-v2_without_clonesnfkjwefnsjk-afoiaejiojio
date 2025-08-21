//GPT-4o-mini DATASET v1.0 Category: Building a SMTP Client ; Style: synchronous
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>
#include <openssl/ssl.h>
#include <openssl/err.h>

#define PORT 587 // Typical SMTP port for TLS
#define BUFFER_SIZE 1024

void handle_error(const char *msg) {
    perror(msg);
    exit(EXIT_FAILURE);
}

void smtp_send_command(SSL *ssl, const char *cmd) {
    SSL_write(ssl, cmd, strlen(cmd));
    char buffer[BUFFER_SIZE];
    SSL_read(ssl, buffer, sizeof(buffer)-1);
    buffer[BUFFER_SIZE - 1] = '\0'; // Ensure null termination
    printf("SMTP Response: %s", buffer);
}

int main() {
    const char *smtp_server = "smtp.example.com"; // Change to your SMTP server
    const char *username = "your_email@example.com"; // Your email
    const char *password = "your_password"; // Your email password

    SSL_library_init();
    OpenSSL_add_all_algorithms();
    SSL_load_error_strings();
    
    SSL_CTX *ctx = SSL_CTX_new(TLS_client_method());
    if (!ctx) handle_error("SSL_CTX_new");

    int sock;
    struct sockaddr_in server_addr;
    
    sock = socket(AF_INET, SOCK_STREAM, 0);
    if (sock < 0) handle_error("socket");

    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(PORT);
    server_addr.sin_addr.s_addr = inet_addr("YOUR_SERVER_IP"); // Change as needed

    if (connect(sock, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
        close(sock);
        handle_error("connect");
    }

    SSL *ssl = SSL_new(ctx);
    SSL_set_fd(ssl, sock);
    if (SSL_connect(ssl) != 1) handle_error("SSL_connect");

    smtp_send_command(ssl, "HELO localhost\r\n");
    smtp_send_command(ssl, "AUTH LOGIN\r\n");
    smtp_send_command(ssl, "your_base64_encoded_username\r\n"); // Base64 encode your username
    smtp_send_command(ssl, "your_base64_encoded_password\r\n"); // Base64 encode your password

    smtp_send_command(ssl, "MAIL FROM:<your_email@example.com>\r\n");
    smtp_send_command(ssl, "RCPT TO:<recipient@example.com>\r\n"); // Change to recipient email
    smtp_send_command(ssl, "DATA\r\n");
    smtp_send_command(ssl, "Subject: Test Email\r\n");
    smtp_send_command(ssl, "This is a test email sent from a C SMTP client.\r\n");
    smtp_send_command(ssl, ".\r\n");
    
    smtp_send_command(ssl, "QUIT\r\n");

    SSL_shutdown(ssl);
    SSL_free(ssl);
    close(sock);
    SSL_CTX_free(ctx);
    return 0;
}