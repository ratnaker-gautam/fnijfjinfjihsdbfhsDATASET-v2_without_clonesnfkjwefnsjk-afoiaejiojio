//GEMINI-pro DATASET v1.0 Category: Chat server ; Style: secure
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <openssl/ssl.h>
#include <openssl/err.h>

#define PORT 4433
#define MAX_CLIENTS 10

int main() {
    // Initialize the OpenSSL library
    SSL_library_init();
    SSL_load_error_strings();

    // Create a new SSL context
    SSL_CTX *ctx = SSL_CTX_new(TLSv1_2_server_method());
    if (ctx == NULL) {
        ERR_print_errors_fp(stderr);
        exit(1);
    }

    // Load the server certificate and private key
    if (SSL_CTX_use_certificate_file(ctx, "server.crt", SSL_FILETYPE_PEM) <= 0) {
        ERR_print_errors_fp(stderr);
        exit(1);
    }
    if (SSL_CTX_use_PrivateKey_file(ctx, "server.key", SSL_FILETYPE_PEM) <= 0) {
        ERR_print_errors_fp(stderr);
        exit(1);
    }

    // Create a new TCP socket
    int sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd < 0) {
        perror("socket");
        exit(1);
    }

    // Set the socket to be reusable
    int opt = 1;
    if (setsockopt(sockfd, SOL_SOCKET, SO_REUSEADDR, &opt, sizeof(opt)) < 0) {
        perror("setsockopt");
        exit(1);
    }

    // Bind the socket to the specified port
    struct sockaddr_in servaddr;
    memset(&servaddr, 0, sizeof(servaddr));
    servaddr.sin_family = AF_INET;
    servaddr.sin_addr.s_addr = htonl(INADDR_ANY);
    servaddr.sin_port = htons(PORT);
    if (bind(sockfd, (struct sockaddr *)&servaddr, sizeof(servaddr)) < 0) {
        perror("bind");
        exit(1);
    }

    // Listen for incoming connections
    if (listen(sockfd, MAX_CLIENTS) < 0) {
        perror("listen");
        exit(1);
    }

    // Accept incoming connections and handle them in a loop
    while (1) {
        struct sockaddr_in cliaddr;
        socklen_t clilen = sizeof(cliaddr);
        int newsockfd = accept(sockfd, (struct sockaddr *)&cliaddr, &clilen);
        if (newsockfd < 0) {
            perror("accept");
            continue;
        }

        // Create a new SSL session
        SSL *ssl = SSL_new(ctx);
        if (ssl == NULL) {
            ERR_print_errors_fp(stderr);
            close(newsockfd);
            continue;
        }

        // Set the SSL session to use the socket
        if (SSL_set_fd(ssl, newsockfd) <= 0) {
            ERR_print_errors_fp(stderr);
            SSL_free(ssl);
            close(newsockfd);
            continue;
        }

        // Perform the SSL handshake
        if (SSL_accept(ssl) <= 0) {
            ERR_print_errors_fp(stderr);
            SSL_free(ssl);
            close(newsockfd);
            continue;
        }

        // Get the client's certificate
        X509 *client_cert = SSL_get_peer_certificate(ssl);
        if (client_cert == NULL) {
            ERR_print_errors_fp(stderr);
            SSL_free(ssl);
            close(newsockfd);
            continue;
        }

        // Print the client's certificate information
        char *subject = X509_NAME_oneline(X509_get_subject_name(client_cert), NULL, 0);
        printf("Client certificate: %s\n", subject);
        OPENSSL_free(subject);

        // Free the client's certificate
        X509_free(client_cert);

        // Handle the client's request
        char buf[1024];
        while (1) {
            // Read data from the client
            int n = SSL_read(ssl, buf, sizeof(buf));
            if (n <= 0) {
                ERR_print_errors_fp(stderr);
                SSL_free(ssl);
                close(newsockfd);
                break;
            }

            // Write data back to the client
            if (SSL_write(ssl, buf, n) <= 0) {
                ERR_print_errors_fp(stderr);
                SSL_free(ssl);
                close(newsockfd);
                break;
            }
        }

        // Free the SSL session
        SSL_free(ssl);

        // Close the socket
        close(newsockfd);
    }

    // Close the TCP socket
    close(sockfd);

    // Free the SSL context
    SSL_CTX_free(ctx);

    return 0;
}