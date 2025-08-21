//Falcon2-11B DATASET v1.0 Category: Building a IMAP Client ; Style: portable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <netdb.h>
#include <openssl/ssl.h>
#include <openssl/err.h>

// Function to connect to the IMAP server
int connect_to_imap_server(char *host, int port, SSL *ssl) {
    int sockfd = -1;
    struct sockaddr_in server_addr;
    socklen_t server_addr_len = sizeof(server_addr);

    sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd < 0) {
        fprintf(stderr, "Error: Failed to create socket\n");
        return -1;
    }

    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(port);
    if (inet_pton(AF_INET, host, &server_addr.sin_addr) <= 0) {
        fprintf(stderr, "Error: Invalid hostname\n");
        return -1;
    }

    if (connect(sockfd, (struct sockaddr *)&server_addr, server_addr_len) < 0) {
        fprintf(stderr, "Error: Failed to connect to the server\n");
        return -1;
    }

    if (ssl!= NULL) {
        SSL_set_fd(ssl, sockfd);
        SSL_connect(ssl);
    }

    return sockfd;
}

// Function to send a login request to the IMAP server
int send_login_request(SSL *ssl, char *username, char *password) {
    int result = -1;
    char buffer[1024];

    snprintf(buffer, sizeof(buffer), "LOGIN %s %s\r\n", username, password);
    result = SSL_write(ssl, buffer, strlen(buffer));

    return result;
}

// Function to receive the response from the IMAP server
int receive_response(SSL *ssl, char *response, int max_length) {
    int result = -1;
    int length = 0;

    while (length < max_length && result == -1) {
        result = SSL_read(ssl, response + length, max_length - length);
        if (result < 0) {
            fprintf(stderr, "Error: Failed to read from the server\n");
            break;
        }
        length += result;
    }

    return length;
}

// Function to send a search request to the IMAP server
int send_search_request(SSL *ssl, char *search_criteria) {
    int result = -1;
    char buffer[1024];

    snprintf(buffer, sizeof(buffer), "SEARCH %s\r\n", search_criteria);
    result = SSL_write(ssl, buffer, strlen(buffer));

    return result;
}

// Function to receive the search results from the IMAP server
int receive_search_results(SSL *ssl, char *search_results, int max_length) {
    int result = -1;
    int length = 0;

    while (length < max_length && result == -1) {
        result = SSL_read(ssl, search_results + length, max_length - length);
        if (result < 0) {
            fprintf(stderr, "Error: Failed to read from the server\n");
            break;
        }
        length += result;
    }

    return length;
}

// Function to close the connection to the IMAP server
void close_connection(SSL *ssl) {
    SSL_shutdown(ssl);
    SSL_free(ssl);
}

int main() {
    char *host = "imap.example.com";
    int port = 993;
    SSL_CTX *ctx;
    SSL *ssl;
    char username[256];
    char password[256];
    char search_criteria[256];
    char search_results[4096];
    int max_length = sizeof(search_results);

    ctx = SSL_CTX_new(TLS_client_method());
    if (ctx == NULL) {
        fprintf(stderr, "Error: Failed to create SSL context\n");
        return -1;
    }

    ssl = SSL_new(ctx);
    if (ssl == NULL) {
        fprintf(stderr, "Error: Failed to create SSL connection\n");
        SSL_CTX_free(ctx);
        return -1;
    }

    memset(search_criteria, 0, sizeof(search_criteria));
    memset(search_results, 0, sizeof(search_results));

    printf("Enter username: ");
    fgets(username, sizeof(username), stdin);
    strtok(username, "\n");
    printf("Enter password: ");
    fgets(password, sizeof(password), stdin);
    strtok(password, "\n");

    int sockfd = connect_to_imap_server(host, port, ssl);
    if (sockfd < 0) {
        fprintf(stderr, "Error: Failed to connect to the server\n");
        SSL_free(ssl);
        SSL_CTX_free(ctx);
        return -1;
    }

    int login_result = send_login_request(ssl, username, password);
    if (login_result < 0) {
        fprintf(stderr, "Error: Failed to login\n");
        close_connection(ssl);
        SSL_CTX_free(ctx);
        return -1;
    }

    int search_result = send_search_request(ssl, search_criteria);
    if (search_result < 0) {
        fprintf(stderr, "Error: Failed to search\n");
        close_connection(ssl);
        SSL_CTX_free(ctx);
        return -1;
    }

    int search_results_length = receive_search_results(ssl, search_results, max_length);
    if (search_results_length < 0) {
        fprintf(stderr, "Error: Failed to receive search results\n");
        close_connection(ssl);
        SSL_CTX_free(ctx);
        return -1;
    }

    printf("Search results:\n%s\n", search_results);

    close_connection(ssl);
    SSL_CTX_free(ctx);

    return 0;
}