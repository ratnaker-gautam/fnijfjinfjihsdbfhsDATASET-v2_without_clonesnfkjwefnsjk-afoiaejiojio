//GEMINI-pro DATASET v1.0 Category: Client Server Application ; Style: secure
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <arpa/inet.h>
#include <sys/socket.h>
#include <unistd.h>
#include <openssl/ssl.h>
#include <openssl/err.h>

#define SERVER_CERT "server.crt"
#define SERVER_KEY "server.key"
#define CA_CERT "ca.crt"

#define BUF_SIZE 1024

// Error handling function
void handle_error(const char *msg) {
    fprintf(stderr, "%s\n", msg);
    ERR_print_errors_fp(stderr);
    exit(EXIT_FAILURE);
}

// Create and configure the SSL context
SSL_CTX *create_ssl_context(void) {
    SSL_CTX *ctx = SSL_CTX_new(TLS_method());
    if (!ctx) {
        handle_error("SSL_CTX_new");
    }

    // Load the server certificate and private key
    if (SSL_CTX_use_certificate_file(ctx, SERVER_CERT, SSL_FILETYPE_PEM) <= 0) {
        handle_error("SSL_CTX_use_certificate_file");
    }
    if (SSL_CTX_use_PrivateKey_file(ctx, SERVER_KEY, SSL_FILETYPE_PEM) <= 0) {
        handle_error("SSL_CTX_use_PrivateKey_file");
    }

    // Load the CA certificate
    if (SSL_CTX_load_verify_locations(ctx, CA_CERT, NULL) <= 0) {
        handle_error("SSL_CTX_load_verify_locations");
    }

    // Set verification parameters
    SSL_CTX_set_verify(ctx, SSL_VERIFY_PEER | SSL_VERIFY_FAIL_IF_NO_PEER_CERT, NULL);
    SSL_CTX_set_verify_depth(ctx, 1);

    return ctx;
}

// Create the server socket
int create_server_socket(void) {
    int sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd < 0) {
        handle_error("socket");
    }

    struct sockaddr_in server_addr;
    memset(&server_addr, 0, sizeof(server_addr));
    server_addr.sin_family = AF_INET;
    server_addr.sin_addr.s_addr = INADDR_ANY;
    server_addr.sin_port = htons(4433);

    if (bind(sockfd, (struct sockaddr *) &server_addr, sizeof(server_addr)) < 0) {
        handle_error("bind");
    }

    if (listen(sockfd, 5) < 0) {
        handle_error("listen");
    }

    return sockfd;
}

// Accept client connections
int accept_client(int sockfd) {
    struct sockaddr_in client_addr;
    socklen_t client_addr_len = sizeof(client_addr);

    int clientfd = accept(sockfd, (struct sockaddr *) &client_addr, &client_addr_len);
    if (clientfd < 0) {
        handle_error("accept");
    }

    return clientfd;
}

// Perform SSL handshake
SSL *perform_ssl_handshake(int clientfd) {
    SSL_CTX *ctx = create_ssl_context();
    SSL *ssl = SSL_new(ctx);
    if (!ssl) {
        handle_error("SSL_new");
    }

    if (SSL_set_fd(ssl, clientfd) <= 0) {
        handle_error("SSL_set_fd");
    }

    if (SSL_accept(ssl) <= 0) {
        handle_error("SSL_accept");
    }

    return ssl;
}

// Read data from the client
int read_client_data(SSL *ssl) {
    char buf[BUF_SIZE];
    int bytes_read = SSL_read(ssl, buf, BUF_SIZE);
    if (bytes_read < 0) {
        handle_error("SSL_read");
    }

    printf("Received from client: %s\n", buf);

    return bytes_read;
}

// Write data to the client
int write_client_data(SSL *ssl, const char *data) {
    int bytes_written = SSL_write(ssl, data, strlen(data));
    if (bytes_written < 0) {
        handle_error("SSL_write");
    }

    return bytes_written;
}

// Close the SSL connection
void close_ssl_connection(SSL *ssl) {
    SSL_shutdown(ssl);
    SSL_free(ssl);
}

// Main function
int main(void) {
    int sockfd = create_server_socket();
    int clientfd = accept_client(sockfd);
    SSL *ssl = perform_ssl_handshake(clientfd);

    while (1) {
        int bytes_read = read_client_data(ssl);
        if (bytes_read == 0) {
            break;
        }

        write_client_data(ssl, "Hello from the server!");
    }

    close_ssl_connection(ssl);
    close(clientfd);
    close(sockfd);

    return EXIT_SUCCESS;
}