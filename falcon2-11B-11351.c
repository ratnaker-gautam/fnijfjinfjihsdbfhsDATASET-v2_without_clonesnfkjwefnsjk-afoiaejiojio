//Falcon2-11B DATASET v1.0 Category: Building a IMAP Client ; Style: enthusiastic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <netdb.h>
#include <openssl/ssl.h>
#include <openssl/err.h>
#include <openssl/crypto.h>

#define SERVER_IP "imap.example.com"
#define SERVER_PORT 993
#define BUFFER_SIZE 1024
#define CRLF "\r\n"

int main(int argc, char *argv[]) {
    SSL_library_init();
    OpenSSL_add_all_algorithms();

    int socket_fd, conn_fd, retval;
    struct sockaddr_in server_addr;
    char buffer[BUFFER_SIZE];

    socket_fd = socket(AF_INET, SOCK_STREAM, 0);
    if (socket_fd == -1) {
        perror("socket failed");
        exit(EXIT_FAILURE);
    }

    memset(&server_addr, 0, sizeof(server_addr));
    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(SERVER_PORT);
    if (inet_pton(AF_INET, SERVER_IP, &server_addr.sin_addr) <= 0) {
        perror("inet_pton failed");
        exit(EXIT_FAILURE);
    }

    retval = connect(socket_fd, (struct sockaddr *)&server_addr, sizeof(server_addr));
    if (retval == -1) {
        perror("connect failed");
        exit(EXIT_FAILURE);
    }

    SSL_CTX *ctx = SSL_CTX_new(TLSv1_2_server_method());
    if (ctx == NULL) {
        perror("SSL_CTX_new failed");
        exit(EXIT_FAILURE);
    }

    SSL *ssl = SSL_new(ctx);
    if (SSL_set_fd(ssl, socket_fd) == 0) {
        perror("SSL_set_fd failed");
        exit(EXIT_FAILURE);
    }

    SSL_set_accept_state(ssl);
    if (SSL_accept(ssl) == 0) {
        perror("SSL_accept failed");
        exit(EXIT_FAILURE);
    }

    char* mail_cmd = "LOGIN \"myusername\" \"mypassword\"\r\n";
    while (1) {
        printf("Enter command: ");
        fflush(stdout);
        if (fgets(buffer, BUFFER_SIZE, stdin) == NULL) {
            break;
        }
        buffer[strcspn(buffer, CRLF)] = '\0';
        int send_len = strlen(buffer);
        if (send(conn_fd, buffer, send_len, 0) == -1) {
            perror("send failed");
            exit(EXIT_FAILURE);
        }
        printf("Server: ");
        fflush(stdout);
        if (SSL_read(ssl, buffer, BUFFER_SIZE) == -1) {
            perror("SSL_read failed");
            exit(EXIT_FAILURE);
        }
        buffer[strcspn(buffer, CRLF)] = '\0';
        printf("%s\n", buffer);
    }

    SSL_shutdown(ssl);
    SSL_free(ssl);
    SSL_CTX_free(ctx);
    close(socket_fd);
    close(conn_fd);

    return 0;
}