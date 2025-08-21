//GPT-4o-mini DATASET v1.0 Category: Building a POP3 Client ; Style: safe
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>
#include <openssl/ssl.h>
#include <openssl/err.h>

#define SERVER_PORT 995 // Standard POP3S port
#define BUFFER_SIZE 4096

void handleError(const char *msg) {
    perror(msg);
    exit(EXIT_FAILURE);
}

void initOpenSSL() {
    SSL_load_error_strings();   
    SSL_library_init();         
}

SSL_CTX *createContext() {
    const SSL_METHOD *method;
    SSL_CTX *ctx;

    method = SSLv23_client_method();
    ctx = SSL_CTX_new(method);
    if (!ctx) {
        handleError("Unable to create SSL context");
    }
    return ctx;
}

void cleanupOpenSSL() {
    ERR_free_strings();
}

void sendCommand(SSL *ssl, const char *cmd) {
    SSL_write(ssl, cmd, strlen(cmd));
    SSL_write(ssl, "\r\n", 2);
}

void readResponse(SSL *ssl, char *response, size_t size) {
    memset(response, 0, size);
    SSL_read(ssl, response, size - 1); 
    printf("Server response: %s\n", response);
}

int main(int argc, char **argv) {
    if (argc < 4) {
        fprintf(stderr, "Usage: %s <server> <username> <password>\n", argv[0]);
        return EXIT_FAILURE;
    }

    const char *pop3_server = argv[1];
    const char *username = argv[2];
    const char *password = argv[3];

    initOpenSSL();
    SSL_CTX *ctx = createContext();

    SSL *ssl;
    int sock;
    struct sockaddr_in server_addr;

    sock = socket(AF_INET, SOCK_STREAM, 0);
    if (sock < 0) {
        handleError("Socket creation failed");
    }

    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(SERVER_PORT);
    server_addr.sin_addr.s_addr = inet_addr(pop3_server); 

    if (connect(sock, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
        handleError("Connection to server failed");
    }

    ssl = SSL_new(ctx);
    SSL_set_fd(ssl, sock);
    
    if (SSL_connect(ssl) <= 0) {
        handleError("SSL connect failed");
    }

    char response[BUFFER_SIZE];
    readResponse(ssl, response, sizeof(response));

    char cmd[BUFFER_SIZE];
    snprintf(cmd, sizeof(cmd), "USER %s", username);
    sendCommand(ssl, cmd);
    readResponse(ssl, response, sizeof(response));

    snprintf(cmd, sizeof(cmd), "PASS %s", password);
    sendCommand(ssl, cmd);
    readResponse(ssl, response, sizeof(response));

    sendCommand(ssl, "LIST");
    readResponse(ssl, response, sizeof(response));

    sendCommand(ssl, "RETR 1");
    readResponse(ssl, response, sizeof(response));

    sendCommand(ssl, "QUIT");
    readResponse(ssl, response, sizeof(response));

    SSL_shutdown(ssl);
    SSL_free(ssl);
    close(sock);
    SSL_CTX_free(ctx);
    cleanupOpenSSL();

    return EXIT_SUCCESS;
}