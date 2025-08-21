//GPT-4o-mini DATASET v1.0 Category: Building a SMTP Client ; Style: high level of detail
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>
#include <netinet/in.h>
#include <openssl/ssl.h>
#include <openssl/err.h>

#define SMTP_SERVER "smtp.example.com" // Replace with your SMTP server
#define SMTP_PORT 587
#define BUFFER_SIZE 1024

void handle_error(const char *msg) {
    perror(msg);
    exit(EXIT_FAILURE);
}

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
        handle_error("Unable to create SSL context");
    }
    SSL_CTX_set_options(ctx, SSL_OP_NO_TLSv1 | SSL_OP_NO_TLSv1_1);
    return ctx;
}

SMTPClient(const char *to, const char *from, const char *subject, const char *message) {
    int sockfd;
    struct sockaddr_in server_addr;
    char buffer[BUFFER_SIZE];

    // Create socket
    if ((sockfd = socket(AF_INET, SOCK_STREAM, 0)) < 0) {
        handle_error("Socket creation failed");
    }

    // Setup server address structure
    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(SMTP_PORT);
    server_addr.sin_addr.s_addr = inet_addr("192.0.2.1"); // Replace with actual server IP

    // Connect to the SMTP server
    if (connect(sockfd, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
        handle_error("Connection to the SMTP server failed");
    }
    
    // Initialize OpenSSL
    init_openssl();
    SSL_CTX *ctx = create_context();
    SSL *ssl = SSL_new(ctx);
    SSL_set_fd(ssl, sockfd);
   
    // Perform TLS handshake
    if (SSL_connect(ssl) <= 0) {
        handle_error("TLS handshake failed");
    }

    // Read server response
    SSL_read(ssl, buffer, BUFFER_SIZE);
    printf("Server: %s", buffer);

    // Send HELO command
    sprintf(buffer, "HELO localhost\r\n");
    SSL_write(ssl, buffer, strlen(buffer));
    SSL_read(ssl, buffer, BUFFER_SIZE);
    printf("Server: %s", buffer);

    // Start the authentication (optional, if needed)
    sprintf(buffer, "AUTH LOGIN\r\n");
    SSL_write(ssl, buffer, strlen(buffer));
    SSL_read(ssl, buffer, BUFFER_SIZE);
    printf("Server: %s", buffer);

    // Send username and password in base64 (this is a simple example and should use secure methods)
    sprintf(buffer, "username_in_base64_here\r\n");
    SSL_write(ssl, buffer, strlen(buffer));
    SSL_read(ssl, buffer, BUFFER_SIZE);
    printf("Server: %s", buffer);

    sprintf(buffer, "password_in_base64_here\r\n");
    SSL_write(ssl, buffer, strlen(buffer));
    SSL_read(ssl, buffer, BUFFER_SIZE);
    printf("Server: %s", buffer);

    // Send email
    sprintf(buffer, "MAIL FROM: <%s>\r\n", from);
    SSL_write(ssl, buffer, strlen(buffer));
    SSL_read(ssl, buffer, BUFFER_SIZE);
    printf("Server: %s", buffer);

    sprintf(buffer, "RCPT TO: <%s>\r\n", to);
    SSL_write(ssl, buffer, strlen(buffer));
    SSL_read(ssl, buffer, BUFFER_SIZE);
    printf("Server: %s", buffer);

    sprintf(buffer, "DATA\r\n");
    SSL_write(ssl, buffer, strlen(buffer));
    SSL_read(ssl, buffer, BUFFER_SIZE);
    printf("Server: %s", buffer);

    sprintf(buffer, "Subject: %s\r\n\r\n%s\r\n.\r\n", subject, message);
    SSL_write(ssl, buffer, strlen(buffer));
    SSL_read(ssl, buffer, BUFFER_SIZE);
    printf("Server: %s", buffer);

    // Finish the conversation
    sprintf(buffer, "QUIT\r\n");
    SSL_write(ssl, buffer, strlen(buffer));
    SSL_read(ssl, buffer, BUFFER_SIZE);
    printf("Server: %s", buffer);

    // Cleanup
    SSL_free(ssl);
    close(sockfd);
    SSL_CTX_free(ctx);
    cleanup_openssl();
}

int main(int argc, char *argv[]) {
    if (argc != 5) {
        fprintf(stderr, "Usage: %s <to> <from> <subject> <message>\n", argv[0]);
        exit(EXIT_FAILURE);
    }

    const char *to = argv[1];
    const char *from = argv[2];
    const char *subject = argv[3];
    const char *message = argv[4];

    SMTPClient(to, from, subject, message);
    
    return 0;
}