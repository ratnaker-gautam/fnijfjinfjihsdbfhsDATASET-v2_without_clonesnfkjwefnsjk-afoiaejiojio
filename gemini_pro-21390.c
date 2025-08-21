//GEMINI-pro DATASET v1.0 Category: Socket programming ; Style: secure
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <sys/types.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <unistd.h>
#include <signal.h>
#include <openssl/ssl.h>
#include <openssl/err.h>

#define PORT 4433
#define BACKLOG 10
#define MAX_CLIENTS 10

void handle_client(int client_fd);
void handle_error(const char *msg);

int main() {
    int server_fd, client_fd;
    struct sockaddr_in server_addr, client_addr;
    socklen_t client_addr_len;
    SSL_CTX *ctx;
    SSL *ssl;
    
    // Initialize OpenSSL
    SSL_library_init();
    SSL_load_error_strings();
    ctx = SSL_CTX_new(TLSv1_2_server_method());
    if (ctx == NULL) handle_error("SSL_CTX_new");
    SSL_CTX_set_options(ctx, SSL_OP_NO_SSLv2 | SSL_OP_NO_SSLv3);
    if (SSL_CTX_use_certificate_file(ctx, "server.pem", SSL_FILETYPE_PEM) <= 0) handle_error("SSL_CTX_use_certificate_file");
    if (SSL_CTX_use_PrivateKey_file(ctx, "server.key", SSL_FILETYPE_PEM) <= 0) handle_error("SSL_CTX_use_PrivateKey_file");
    if (SSL_CTX_check_private_key(ctx) <= 0) handle_error("SSL_CTX_check_private_key");
    
    // Create the server socket
    server_fd = socket(AF_INET, SOCK_STREAM, 0);
    if (server_fd == -1) handle_error("socket");
    
    // Set the server address
    memset(&server_addr, 0, sizeof(server_addr));
    server_addr.sin_family = AF_INET;
    server_addr.sin_addr.s_addr = htonl(INADDR_ANY);
    server_addr.sin_port = htons(PORT);
    
    // Bind the server socket to the address
    if (bind(server_fd, (struct sockaddr*)&server_addr, sizeof(server_addr)) == -1) handle_error("bind");
    
    // Listen for incoming connections
    if (listen(server_fd, BACKLOG) == -1) handle_error("listen");
    
    // Accept incoming connections and handle them in a separate thread
    while (1) {
        client_addr_len = sizeof(client_addr);
        client_fd = accept(server_fd, (struct sockaddr*)&client_addr, &client_addr_len);
        if (client_fd == -1) handle_error("accept");
        
        printf("Client connected from %s:%d\n", inet_ntoa(client_addr.sin_addr), ntohs(client_addr.sin_port));
        
        ssl = SSL_new(ctx);
        if (ssl == NULL) handle_error("SSL_new");
        SSL_set_fd(ssl, client_fd);
        if (SSL_accept(ssl) <= 0) handle_error("SSL_accept");
        handle_client(client_fd);
        SSL_free(ssl);
        close(client_fd);
    }
    
    // Close the server socket
    close(server_fd);
    
    // Cleanup OpenSSL
    SSL_CTX_free(ctx);
    EVP_cleanup();
    ERR_free_strings();
    
    return 0;
}

void handle_client(int client_fd) {
    char buffer[1024];
    int n;
    
    while (1) {
        n = read(client_fd, buffer, sizeof(buffer));
        if (n == -1) handle_error("read");
        if (n == 0) break;
        
        if (write(client_fd, buffer, n) == -1) handle_error("write");
    }
}

void handle_error(const char *msg) {
    perror(msg);
    exit(1);
}