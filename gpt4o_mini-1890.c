//GPT-4o-mini DATASET v1.0 Category: Building a POP3 Client ; Style: cheerful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>
#include <netinet/in.h>
#include <openssl/ssl.h>
#include <openssl/err.h>

#define PORT 995
#define SERVER "pop.your-email.com" // Replace with your POP3 server
#define USERNAME "your_email@example.com" // Replace with your email
#define PASSWORD "your_password" // Replace with your email password

void init_openssl() {
    SSL_load_error_strings();
    OpenSSL_add_ssl_algorithms();
}

void cleanup_openssl() {
    EVP_cleanup();
}

SSL* create_ssl_connection(int sock) {
    SSL_CTX *ctx;
    SSL *ssl;

    ctx = SSL_CTX_new(SSLv23_client_method());
    ssl = SSL_new(ctx);
    SSL_set_fd(ssl, sock);
  
    if (SSL_connect(ssl) <= 0) {
        ERR_print_errors_fp(stderr);
    }

    SSL_CTX_free(ctx);
    return ssl;
}

void pop3_command(SSL *ssl, const char *cmd) {
    SSL_write(ssl, cmd, strlen(cmd));
    SSL_write(ssl, "\r\n", 2);
    
    char buffer[1024];
    int bytes;
    while ((bytes = SSL_read(ssl, buffer, sizeof(buffer) - 1)) > 0) {
        buffer[bytes] = '\0';
        printf("%s", buffer);
        if (strstr(buffer, "+OK") || strstr(buffer, "-ERR")) {
            break;
        }
    }
}

void print_welcome_message() {
    printf("🎉 Welcome to the POP3 Client! 🎉\n");
    printf("Let’s fetch your emails with cheer! 🌈\n\n");
}

int main() {
    print_welcome_message();

    init_openssl();

    int sock = socket(AF_INET, SOCK_STREAM, 0);
    struct sockaddr_in server_addr;
    
    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(PORT);
    server_addr.sin_addr.s_addr = inet_addr("93.184.216.34"); // Use a real IP or DNS for your POP3 server

    if (connect(sock, (struct sockaddr*)&server_addr, sizeof(server_addr)) < 0) {
        perror("Connection failed 😢");
        return EXIT_FAILURE;
    }

    SSL *ssl = create_ssl_connection(sock);
    if (!ssl) {
        perror("SSL connection failed 😢");
        close(sock);
        return EXIT_FAILURE;
    }

    pop3_command(ssl, "USER " USERNAME);
    pop3_command(ssl, "PASS " PASSWORD);
    pop3_command(ssl, "LIST");
    pop3_command(ssl, "RETR 1"); // Retrieve the first message

    pop3_command(ssl, "QUIT");
    
    SSL_free(ssl);
    close(sock);
    cleanup_openssl();

    printf("\n✨ Have a splendid day! ✨\n"); 
    return EXIT_SUCCESS;
}