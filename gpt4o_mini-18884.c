//GPT-4o-mini DATASET v1.0 Category: Building a IMAP Client ; Style: ephemeral
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>
#include <netinet/in.h>
#include <openssl/ssl.h>
#include <openssl/err.h>

#define IMAP_PORT 993
#define BUFFER_SIZE 1024

void handle_ssl_error() {
    ERR_print_errors_fp(stderr);
    exit(EXIT_FAILURE);
}

int connect_to_imap_server(const char *server_ip) {
    int sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd < 0) {
        perror("Socket creation failed");
        exit(EXIT_FAILURE);
    }
    
    struct sockaddr_in serv_addr;
    memset(&serv_addr, 0, sizeof(serv_addr));
    serv_addr.sin_family = AF_INET;
    serv_addr.sin_port = htons(IMAP_PORT);
    
    if (inet_pton(AF_INET, server_ip, &serv_addr.sin_addr) <= 0) {
        perror("Invalid address/ Address not supported");
        exit(EXIT_FAILURE);
    }
    
    if (connect(sockfd, (struct sockaddr*)&serv_addr, sizeof(serv_addr)) < 0) {
        perror("Connection failed");
        exit(EXIT_FAILURE);
    }
    
    return sockfd;
}

void ssl_init(SSL_CTX **ctx) {
    SSL_library_init();
    OpenSSL_add_all_algorithms();
    SSL_load_error_strings();
    
    *ctx = SSL_CTX_new(SSLv23_client_method());
    if (!*ctx) {
        handle_ssl_error();
    }
}

void imap_login(SSL *ssl, const char *username, const char *password) {
    char buffer[BUFFER_SIZE] = {0};
    
    sprintf(buffer, "a001 LOGIN %s %s\r\n", username, password);
    SSL_write(ssl, buffer, strlen(buffer));
    SSL_read(ssl, buffer, sizeof(buffer) - 1);
    printf("Response: %s\n", buffer);
}

void fetch_mailbox_list(SSL *ssl) {
    char buffer[BUFFER_SIZE] = {0};

    sprintf(buffer, "a002 LIST \"\" \"*\"\r\n");
    SSL_write(ssl, buffer, strlen(buffer));
    SSL_read(ssl, buffer, sizeof(buffer) - 1);
    printf("Mailbox List:\n%s", buffer);
}

void fetch_email(SSL *ssl, const char *mailbox) {
    char buffer[BUFFER_SIZE] = {0};

    sprintf(buffer, "a003 SELECT \"%s\"\r\n", mailbox);
    SSL_write(ssl, buffer, strlen(buffer));
    SSL_read(ssl, buffer, sizeof(buffer) - 1);
    printf("Selected Mailbox: %s\n", buffer);
}

void cleanup(SSL *ssl, SSL_CTX *ctx) {
    SSL_shutdown(ssl);
    SSL_free(ssl);
    SSL_CTX_free(ctx);
    EVP_cleanup();
}

int main(int argc, char *argv[]) {
    if (argc != 4) {
        printf("Usage: %s <server_ip> <username> <password>\n", argv[0]);
        return EXIT_FAILURE;
    }
    
    const char *server_ip = argv[1];
    const char *username = argv[2];
    const char *password = argv[3];
    
    SSL_CTX *ctx;
    ssl_init(&ctx);
    
    int sockfd = connect_to_imap_server(server_ip);
    SSL *ssl = SSL_new(ctx);
    SSL_set_fd(ssl, sockfd);
    
    if (SSL_connect(ssl) <= 0) {
        handle_ssl_error();
    }
    
    char buffer[BUFFER_SIZE];
    SSL_read(ssl, buffer, sizeof(buffer) - 1);
    printf("Server Response: %s\n", buffer);

    imap_login(ssl, username, password);
    fetch_mailbox_list(ssl);
    
    char mailbox[256];
    printf("Enter mailbox to fetch emails: ");
    fgets(mailbox, sizeof(mailbox), stdin);
    mailbox[strcspn(mailbox, "\n")] = 0; // Remove newline character
    
    fetch_email(ssl, mailbox);
    
    cleanup(ssl, ctx);
    close(sockfd);
    
    return EXIT_SUCCESS;
}