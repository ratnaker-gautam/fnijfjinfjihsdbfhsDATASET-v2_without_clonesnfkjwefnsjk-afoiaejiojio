//Code Llama-13B DATASET v1.0 Category: Building a IMAP Client ; Style: systematic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <openssl/ssl.h>
#include <openssl/err.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <sys/socket.h>
#include <unistd.h>

#define IMAP_PORT 993
#define IMAP_CMD_SIZE 1024
#define IMAP_RESP_SIZE 1024

int main(int argc, char *argv[]) {
    if (argc != 2) {
        printf("Usage: %s <IMAP_SERVER_ADDRESS>\n", argv[0]);
        return 1;
    }

    const char *imap_server = argv[1];
    int sock = socket(AF_INET, SOCK_STREAM, 0);
    if (sock == -1) {
        perror("socket");
        return 1;
    }

    struct sockaddr_in server_addr;
    memset(&server_addr, 0, sizeof(server_addr));
    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(IMAP_PORT);
    server_addr.sin_addr.s_addr = inet_addr(imap_server);
    if (connect(sock, (struct sockaddr *)&server_addr, sizeof(server_addr)) == -1) {
        perror("connect");
        return 1;
    }

    SSL_CTX *ctx = SSL_CTX_new(TLS_client_method());
    if (ctx == NULL) {
        perror("SSL_CTX_new");
        return 1;
    }

    SSL *ssl = SSL_new(ctx);
    if (ssl == NULL) {
        perror("SSL_new");
        return 1;
    }

    SSL_set_fd(ssl, sock);
    if (SSL_connect(ssl) == -1) {
        perror("SSL_connect");
        return 1;
    }

    char imap_cmd[IMAP_CMD_SIZE];
    char imap_resp[IMAP_RESP_SIZE];
    while (1) {
        printf("IMAP> ");
        fgets(imap_cmd, sizeof(imap_cmd), stdin);
        if (strncmp(imap_cmd, "exit", 4) == 0) {
            break;
        }

        SSL_write(ssl, imap_cmd, strlen(imap_cmd));
        SSL_read(ssl, imap_resp, sizeof(imap_resp));
        printf("%s\n", imap_resp);
    }

    SSL_free(ssl);
    SSL_CTX_free(ctx);
    close(sock);

    return 0;
}