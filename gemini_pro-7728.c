//GEMINI-pro DATASET v1.0 Category: Networking ; Style: secure
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <arpa/inet.h>
#include <unistd.h>
#include <openssl/ssl.h>
#include <openssl/err.h>

// Define the maximum size of the buffer for receiving data.
#define BUFFER_SIZE 4096

// Define the port number to use.
#define PORT 8080

// Define the IP address of the server.
#define IP_ADDRESS "127.0.0.1"

// Define the certificate file to use.
#define CERTIFICATE_FILE "server.crt"

// Define the private key file to use.
#define PRIVATE_KEY_FILE "server.key"

// Define the root certificate file to use.
#define ROOT_CERTIFICATE_FILE "root.crt"

// Create a new socket.
int create_socket() {
    int socket_fd = socket(AF_INET, SOCK_STREAM, 0);
    if (socket_fd == -1) {
        perror("Failed to create socket");
        exit(EXIT_FAILURE);
    }

    return socket_fd;
}

// Bind the socket to the specified IP address and port.
void bind_socket(int socket_fd, char *ip_address, int port) {
    struct sockaddr_in server_address;
    memset(&server_address, 0, sizeof(server_address));
    server_address.sin_family = AF_INET;
    server_address.sin_addr.s_addr = inet_addr(ip_address);
    server_address.sin_port = htons(port);

    if (bind(socket_fd, (struct sockaddr *)&server_address, sizeof(server_address)) == -1) {
        perror("Failed to bind socket");
        exit(EXIT_FAILURE);
    }
}

// Listen for incoming connections on the socket.
void listen_for_connections(int socket_fd) {
    if (listen(socket_fd, 10) == -1) {
        perror("Failed to listen for connections");
        exit(EXIT_FAILURE);
    }
}

// Accept an incoming connection on the socket.
int accept_connection(int socket_fd) {
    int client_socket_fd = accept(socket_fd, NULL, NULL);
    if (client_socket_fd == -1) {
        perror("Failed to accept connection");
        exit(EXIT_FAILURE);
    }

    return client_socket_fd;
}

// Perform an SSL handshake on the specified socket.
SSL *perform_ssl_handshake(int socket_fd, SSL_CTX *ssl_ctx) {
    SSL *ssl = SSL_new(ssl_ctx);
    if (ssl == NULL) {
        ERR_print_errors_fp(stderr);
        exit(EXIT_FAILURE);
    }

    if (SSL_set_fd(ssl, socket_fd) == 0) {
        ERR_print_errors_fp(stderr);
        exit(EXIT_FAILURE);
    }

    if (SSL_accept(ssl) != 1) {
        ERR_print_errors_fp(stderr);
        exit(EXIT_FAILURE);
    }

    return ssl;
}

// Create an SSL context using the specified certificate and private key files.
SSL_CTX *create_ssl_context(char *certificate_file, char *private_key_file) {
    SSL_CTX *ssl_ctx = SSL_CTX_new(TLS_server_method());
    if (ssl_ctx == NULL) {
        ERR_print_errors_fp(stderr);
        exit(EXIT_FAILURE);
    }

    if (SSL_CTX_use_certificate_file(ssl_ctx, certificate_file, SSL_FILETYPE_PEM) != 1) {
        ERR_print_errors_fp(stderr);
        exit(EXIT_FAILURE);
    }

    if (SSL_CTX_use_PrivateKey_file(ssl_ctx, private_key_file, SSL_FILETYPE_PEM) != 1) {
        ERR_print_errors_fp(stderr);
        exit(EXIT_FAILURE);
    }

    if (SSL_CTX_load_verify_locations(ssl_ctx, ROOT_CERTIFICATE_FILE, NULL) != 1) {
        ERR_print_errors_fp(stderr);
        exit(EXIT_FAILURE);
    }

    return ssl_ctx;
}

// Receive data from the specified SSL connection.
int receive_data(SSL *ssl, char *buffer, int buffer_size) {
    int bytes_received = SSL_read(ssl, buffer, buffer_size);
    if (bytes_received == -1) {
        ERR_print_errors_fp(stderr);
        exit(EXIT_FAILURE);
    }

    return bytes_received;
}

// Send data to the specified SSL connection.
int send_data(SSL *ssl, char *buffer, int buffer_size) {
    int bytes_sent = SSL_write(ssl, buffer, buffer_size);
    if (bytes_sent == -1) {
        ERR_print_errors_fp(stderr);
        exit(EXIT_FAILURE);
    }

    return bytes_sent;
}

// Close the specified SSL connection.
void close_ssl_connection(SSL *ssl) {
    SSL_shutdown(ssl);
    SSL_free(ssl);
}

// Close the specified socket.
void close_socket(int socket_fd) {
    close(socket_fd);
}

// Main function.
int main() {
    // Initialize the OpenSSL library.
    SSL_library_init();

    // Create an SSL context.
    SSL_CTX *ssl_ctx = create_ssl_context(CERTIFICATE_FILE, PRIVATE_KEY_FILE);

    // Create a new socket.
    int socket_fd = create_socket();

    // Bind the socket to the specified IP address and port.
    bind_socket(socket_fd, IP_ADDRESS, PORT);

    // Listen for incoming connections on the socket.
    listen_for_connections(socket_fd);

    while (1) {
        // Accept an incoming connection on the socket.
        int client_socket_fd = accept_connection(socket_fd);

        // Perform an SSL handshake on the client socket.
        SSL *ssl = perform_ssl_handshake(client_socket_fd, ssl_ctx);

        // Receive data from the client.
        char buffer[BUFFER_SIZE];
        int bytes_received = receive_data(ssl, buffer, BUFFER_SIZE);

        // Send data to the client.
        int bytes_sent = send_data(ssl, buffer, bytes_received);

        // Close the SSL connection.
        close_ssl_connection(ssl);

        // Close the client socket.
        close_socket(client_socket_fd);
    }

    // Close the socket.
    close_socket(socket_fd);

    // Clean up the OpenSSL library.
    EVP_cleanup();

    return EXIT_SUCCESS;
}