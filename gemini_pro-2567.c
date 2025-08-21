//GEMINI-pro DATASET v1.0 Category: Building a IMAP Client ; Style: enthusiastic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <errno.h>

#include <sys/types.h>
#include <sys/socket.h>
#include <arpa/inet.h>

#include <openssl/ssl.h>
#include <openssl/err.h>

#define MAX_LINE 1024

/*
 * Send an IMAP command and receive the server response.
 */
char *imap_send_command(SSL *ssl, const char *command)
{
    int len;
    char *response = NULL;
    char buf[MAX_LINE];

    len = strlen(command);
    if (SSL_write(ssl, command, len) != len) {
        fprintf(stderr, "SSL_write() failed: %s\n", ERR_error_string(ERR_get_error(), NULL));
        return NULL;
    }

    response = malloc(MAX_LINE);
    if (!response) {
        fprintf(stderr, "malloc() failed: %s\n", strerror(errno));
        return NULL;
    }

    while (SSL_read(ssl, buf, MAX_LINE) > 0) {
        strcat(response, buf);
    }

    if (SSL_get_error(ssl, SSL_ERROR_ZERO_RETURN)) {
        free(response);
        response = NULL;
    } else if (SSL_get_error(ssl, SSL_ERROR_SYSCALL)) {
        fprintf(stderr, "SSL_read() failed: %s\n", ERR_error_string(ERR_get_error(), NULL));
        free(response);
        response = NULL;
    }

    return response;
}

/*
 * Main program.
 */
int main(int argc, char *argv[])
{
    int sockfd;
    SSL_CTX *ctx;
    SSL *ssl;
    struct sockaddr_in serv_addr;
    char *server, *username, *password;
    char *response;

    if (argc != 4) {
        fprintf(stderr, "Usage: %s <server> <username> <password>\n", argv[0]);
        return EXIT_FAILURE;
    }

    server = argv[1];
    username = argv[2];
    password = argv[3];

    SSL_library_init();
    SSL_load_error_strings();
    ctx = SSL_CTX_new(TLS_client_method());
    if (!ctx) {
        fprintf(stderr, "SSL_CTX_new() failed: %s\n", ERR_error_string(ERR_get_error(), NULL));
        return EXIT_FAILURE;
    }

    sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd < 0) {
        fprintf(stderr, "socket() failed: %s\n", strerror(errno));
        return EXIT_FAILURE;
    }

    memset(&serv_addr, 0, sizeof(serv_addr));
    serv_addr.sin_family = AF_INET;
    serv_addr.sin_port = htons(993);
    if (inet_pton(AF_INET, server, &serv_addr.sin_addr) != 1) {
        fprintf(stderr, "inet_pton() failed: %s\n", strerror(errno));
        return EXIT_FAILURE;
    }

    if (connect(sockfd, (struct sockaddr *)&serv_addr, sizeof(serv_addr)) < 0) {
        fprintf(stderr, "connect() failed: %s\n", strerror(errno));
        return EXIT_FAILURE;
    }

    ssl = SSL_new(ctx);
    if (!ssl) {
        fprintf(stderr, "SSL_new() failed: %s\n", ERR_error_string(ERR_get_error(), NULL));
        return EXIT_FAILURE;
    }

    SSL_set_fd(ssl, sockfd);
    if (SSL_connect(ssl) != 1) {
        fprintf(stderr, "SSL_connect() failed: %s\n", ERR_error_string(ERR_get_error(), NULL));
        return EXIT_FAILURE;
    }

    /* Send the LOGIN command. */
    response = imap_send_command(ssl, "LOGIN %s %s\r\n");
    if (!response) {
        fprintf(stderr, "imap_send_command() failed.\n");
        return EXIT_FAILURE;
    }

    /* Check the response. */
    if (strncmp(response, "+OK LOGIN successful", 20) != 0) {
        fprintf(stderr, "LOGIN failed: %s\n", response);
        free(response);
        return EXIT_FAILURE;
    }

    free(response);

    /* Send the LIST command. */
    response = imap_send_command(ssl, "LIST \"\"\r\n");
    if (!response) {
        fprintf(stderr, "imap_send_command() failed.\n");
        return EXIT_FAILURE;
    }

    /* Check the response. */
    if (strncmp(response, "* LIST (\"\\Noselect\" \"/", 20) != 0) {
        fprintf(stderr, "LIST failed: %s\n", response);
        free(response);
        return EXIT_FAILURE;
    }

    printf("Mailboxes:\n");
    while (strncmp(response, "* LIST (\"\\Noselect\" \"/", 20) == 0) {
        char *mailbox = strtok(response + 21, "\"");
        printf("  %s\n", mailbox);
        response = strtok(NULL, "\r\n");
    }

    free(response);

    /* Send the LOGOUT command. */
    response = imap_send_command(ssl, "LOGOUT\r\n");
    if (!response) {
        fprintf(stderr, "imap_send_command() failed.\n");
        return EXIT_FAILURE;
    }

    /* Check the response. */
    if (strcmp(response, "+OK LOGOUT successful") != 0) {
        fprintf(stderr, "LOGOUT failed: %s\n", response);
        free(response);
        return EXIT_FAILURE;
    }

    free(response);

    SSL_free(ssl);
    SSL_CTX_free(ctx);
    close(sockfd);

    return EXIT_SUCCESS;
}