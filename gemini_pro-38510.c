//GEMINI-pro DATASET v1.0 Category: TCP/IP Programming ; Style: secure
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <string.h>
#include <sys/socket.h>
#include <arpa/inet.h>
#include <netinet/in.h>
#include <openssl/ssl.h>
#include <openssl/err.h>

#define PORT 4433

int main() {
  int sockfd, newsockfd, clientlen;
  struct sockaddr_in serv_addr, cli_addr;
  SSL_CTX *ctx;
  SSL *ssl;
  char buffer[256];

  SSL_library_init();
  SSL_load_error_strings();
  ctx = SSL_CTX_new(TLSv1_2_server_method());
  if (ctx == NULL) {
    ERR_print_errors_fp(stderr);
    exit(1);
  }
  SSL_CTX_set_ecdh_auto(ctx, 1);
  if (SSL_CTX_use_certificate_file(ctx, "server.crt", SSL_FILETYPE_PEM) <= 0) {
    ERR_print_errors_fp(stderr);
    exit(1);
  }
  if (SSL_CTX_use_PrivateKey_file(ctx, "server.key", SSL_FILETYPE_PEM) <= 0) {
    ERR_print_errors_fp(stderr);
    exit(1);
  }

  sockfd = socket(AF_INET, SOCK_STREAM, 0);
  if (sockfd < 0) {
    perror("socket");
    exit(1);
  }

  bzero((char *) &serv_addr, sizeof(serv_addr));
  serv_addr.sin_family = AF_INET;
  serv_addr.sin_addr.s_addr = INADDR_ANY;
  serv_addr.sin_port = htons(PORT);

  if (bind(sockfd, (struct sockaddr *) &serv_addr, sizeof(serv_addr)) < 0) {
    perror("bind");
    exit(1);
  }

  listen(sockfd, 5);

  clientlen = sizeof(cli_addr);

  while (1) {
    newsockfd = accept(sockfd, (struct sockaddr *) &cli_addr, &clientlen);
    if (newsockfd < 0) {
      perror("accept");
      exit(1);
    }

    ssl = SSL_new(ctx);
    if (ssl == NULL) {
      ERR_print_errors_fp(stderr);
      close(newsockfd);
      continue;
    }

    SSL_set_fd(ssl, newsockfd);

    if (SSL_accept(ssl) <= 0) {
      ERR_print_errors_fp(stderr);
      SSL_free(ssl);
      close(newsockfd);
      continue;
    }

    bzero(buffer, 256);
    SSL_read(ssl, buffer, 255);
    printf("Received: %s\n", buffer);

    bzero(buffer, 256);
    strcpy(buffer, "Hello World!");
    SSL_write(ssl, buffer, strlen(buffer));

    SSL_free(ssl);
    close(newsockfd);
  }

  close(sockfd);
  SSL_CTX_free(ctx);
  return 0;
}