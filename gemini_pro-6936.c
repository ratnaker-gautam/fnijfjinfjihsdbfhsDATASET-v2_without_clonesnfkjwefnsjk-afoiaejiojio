//GEMINI-pro DATASET v1.0 Category: Building a IMAP Client ; Style: scalable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdint.h>
#include <errno.h>
#include <time.h>
#include <sys/time.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netdb.h>
#include <arpa/inet.h>
#include <netinet/tcp.h>
#include <openssl/ssl.h>
#include <openssl/err.h>
#include <openssl/bio.h>
#include <openssl/asn1.h>
#include <openssl/evp.h>
#include <openssl/pem.h>
#include <openssl/x509.h>

#define IMAP_PORT 993
#define BUFSIZE 1024

char *imap_host = "imap.gmail.com";
char *imap_user = "my.username@gmail.com";
char *imap_pass = "my.password";
char *imap_folder = "Inbox";

int main(void)
{
    int sockfd;
    struct sockaddr_in servaddr;
    int ret;
    char buf[BUFSIZE];
    BIO *bio;
    SSL_CTX *ctx;
    SSL *ssl;

    // Create a socket
    sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd < 0) {
        perror("socket");
        exit(EXIT_FAILURE);
    }

    // Set the socket options
    int optval = 1;
    ret = setsockopt(sockfd, SOL_SOCKET, SO_REUSEADDR, &optval, sizeof(optval));
    if (ret < 0) {
        perror("setsockopt");
        exit(EXIT_FAILURE);
    }

    // Initialize the server address
    memset(&servaddr, 0, sizeof(servaddr));
    servaddr.sin_family = AF_INET;
    servaddr.sin_port = htons(IMAP_PORT);
    ret = inet_pton(AF_INET, imap_host, &servaddr.sin_addr);
    if (ret < 0) {
        perror("inet_pton");
        exit(EXIT_FAILURE);
    }

    // Connect to the server
    ret = connect(sockfd, (struct sockaddr *) &servaddr, sizeof(servaddr));
    if (ret < 0) {
        perror("connect");
        exit(EXIT_FAILURE);
    }

    // Create a BIO object
    bio = BIO_new_socket(sockfd, BIO_NOCLOSE);
    if (bio == NULL) {
        perror("BIO_new_socket");
        exit(EXIT_FAILURE);
    }

    // Create a SSL_CTX object
    ctx = SSL_CTX_new(TLS_client_method());
    if (ctx == NULL) {
        perror("SSL_CTX_new");
        exit(EXIT_FAILURE);
    }

    // Load the trusted certificates
    ret = SSL_CTX_load_verify_locations(ctx, "cacert.pem", NULL);
    if (ret != 1) {
        perror("SSL_CTX_load_verify_locations");
        exit(EXIT_FAILURE);
    }

    // Create a SSL object
    ssl = SSL_new(ctx);
    if (ssl == NULL) {
        perror("SSL_new");
        exit(EXIT_FAILURE);
    }

    // Set the BIO object for the SSL object
    SSL_set_bio(ssl, bio, bio);

    // Perform the TLS handshake
    ret = SSL_connect(ssl);
    if (ret != 1) {
        perror("SSL_connect");
        exit(EXIT_FAILURE);
    }

    // Send the IMAP login command
    snprintf(buf, BUFSIZE, "A001 LOGIN %s %s\r\n", imap_user, imap_pass);
    ret = SSL_write(ssl, buf, strlen(buf));
    if (ret < 0) {
        perror("SSL_write");
        exit(EXIT_FAILURE);
    }

    // Read the IMAP server response
    memset(buf, 0, BUFSIZE);
    ret = SSL_read(ssl, buf, BUFSIZE - 1);
    if (ret < 0) {
        perror("SSL_read");
        exit(EXIT_FAILURE);
    }

    // Check the IMAP server response
    if (strncmp(buf, "A001 OK LOGIN completed", 23) != 0) {
        printf("IMAP login failed: %s", buf);
        exit(EXIT_FAILURE);
    }

    // Send the IMAP select command
    snprintf(buf, BUFSIZE, "A002 SELECT %s\r\n", imap_folder);
    ret = SSL_write(ssl, buf, strlen(buf));
    if (ret < 0) {
        perror("SSL_write");
        exit(EXIT_FAILURE);
    }

    // Read the IMAP server response
    memset(buf, 0, BUFSIZE);
    ret = SSL_read(ssl, buf, BUFSIZE - 1);
    if (ret < 0) {
        perror("SSL_read");
        exit(EXIT_FAILURE);
    }

    // Check the IMAP server response
    if (strncmp(buf, "A002 OK [READ-ONLY] %s", 21) != 0) {
        printf("IMAP select failed: %s", buf);
        exit(EXIT_FAILURE);
    }

    // Send the IMAP fetch command
    snprintf(buf, BUFSIZE, "A003 FETCH 1:10 (UID RFC822)\r\n");
    ret = SSL_write(ssl, buf, strlen(buf));
    if (ret < 0) {
        perror("SSL_write");
        exit(EXIT_FAILURE);
    }

    // Read the IMAP server response
    memset(buf, 0, BUFSIZE);
    ret = SSL_read(ssl, buf, BUFSIZE - 1);
    if (ret < 0) {
        perror("SSL_read");
        exit(EXIT_FAILURE);
    }

    // Check the IMAP server response
    if (strncmp(buf, "A003 OK [10] ", 13) != 0) {
        printf("IMAP fetch failed: %s", buf);
        exit(EXIT_FAILURE);
    }

    // Parse the IMAP server response
    int uid;
    char *rfc822;
    sscanf(buf, "A003 OK [%d] {%ld}\n%s", &uid, &rfc822, &rfc822);

    // Print the UID and RFC822 data
    printf("UID: %d\n", uid);
    printf("RFC822:\n%s", rfc822);

    // Send the IMAP logout command
    snprintf(buf, BUFSIZE, "A004 LOGOUT\r\n");
    ret = SSL_write(ssl, buf, strlen(buf));
    if (ret < 0) {
        perror("SSL_write");
        exit(EXIT_FAILURE);
    }

    // Read the IMAP server response
    memset(buf, 0, BUFSIZE);
    ret = SSL_read(ssl, buf, BUFSIZE - 1);
    if (ret < 0) {
        perror("SSL_read");
        exit(EXIT_FAILURE);
    }

    // Check the IMAP server response
    if (strncmp(buf, "A004 OK LOGOUT completed", 25) != 0) {
        printf("IMAP logout failed: %s", buf);
        exit(EXIT_FAILURE);
    }

    // Cleanup
    SSL_free(ssl);
    SSL_CTX_free(ctx);
    BIO_free_all(bio);
    close(sockfd);

    return EXIT_SUCCESS;
}