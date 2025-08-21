//GPT-4o-mini DATASET v1.0 Category: Building a FTP Client ; Style: brave
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>
#include <netinet/in.h>
#include <fcntl.h>
#include <pthread.h>
#include <openssl/ssl.h>
#include <openssl/err.h>

#define FTP_PORT 21
#define BUFFER_SIZE 1024

void handle_error(const char *msg) {
    perror(msg);
    exit(EXIT_FAILURE);
}

void init_openssl() {
    SSL_load_error_strings();
    OpenSSL_add_ssl_algorithms();
}

void cleanup_openssl() {
    EVP_cleanup();
}

SSL_CTX *create_context() {
    const SSL_METHOD *method;

    method = SSLv23_client_method();
    SSL_CTX *ctx = SSL_CTX_new(method);
    if (!ctx) {
        handle_error("Unable to create SSL context");
    }
    return ctx;
}

void configure_context(SSL_CTX *ctx) {
    SSL_CTX_set_options(ctx, SSL_OP_NO_SSLv2);
}

void *download_file(void *arg) {
    char *file_name = (char *)arg;
    char buffer[BUFFER_SIZE];
    int fd = open(file_name, O_WRONLY | O_CREAT | O_TRUNC, 0644);
    if (fd < 0) {
        perror("File open failed");
        return NULL;
    }
    
    // Simulate receiving file data. Replace this with actual FTP download logic.
    strcpy(buffer, "Sample file content\n");
    write(fd, buffer, strlen(buffer));
    
    close(fd);
    printf("Downloaded file: %s\n", file_name);
    return NULL;
}

int connect_to_ftp(const char *hostname) {
    int sock;
    struct sockaddr_in server_addr;

    if ((sock = socket(AF_INET, SOCK_STREAM, 0)) < 0) {
        handle_error("Socket creation failed");
    }

    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(FTP_PORT);
    if (inet_pton(AF_INET, hostname, &server_addr.sin_addr) <= 0) {
        handle_error("Invalid address/ Address not supported");
    }

    if (connect(sock, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
        handle_error("Connection failed");
    }

    return sock;
}

void ftp_command(int sock, const char *cmd) {
    send(sock, cmd, strlen(cmd), 0);
    char response[BUFFER_SIZE];
    recv(sock, response, BUFFER_SIZE, 0);
    printf("Server Response: %s\n", response);
}

void list_files(int sock) {
    ftp_command(sock, "LIST\r\n");
}

int main(int argc, char *argv[]) {
    if (argc < 3) {
        fprintf(stderr, "Usage: %s <hostname> <file_to_download>\n", argv[0]);
        exit(EXIT_FAILURE);
    }

    const char *hostname = argv[1];
    const char *file_to_download = argv[2];

    int sock = connect_to_ftp(hostname);
    
    // Initialize OpenSSL
    init_openssl();
    SSL_CTX *ctx = create_context();
    configure_context(ctx);
    
    // Login Simulated (replace with proper login code)
    ftp_command(sock, "USER anonymous\r\n");
    ftp_command(sock, "PASS guest\r\n");
    
    // List files
    list_files(sock);
    
    // Download file
    pthread_t download_thread;
    pthread_create(&download_thread, NULL, download_file, (void *)file_to_download);
    pthread_join(download_thread, NULL);
    
    // Cleanup
    close(sock);
    SSL_CTX_free(ctx);
    cleanup_openssl();

    return 0;
}