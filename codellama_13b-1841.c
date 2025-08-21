//Code Llama-13B DATASET v1.0 Category: Building a IMAP Client ; Style: synchronous
/*
 * Building a IMAP Client example program in a synchronous style
 */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/socket.h>
#include <arpa/inet.h>
#include <netinet/in.h>
#include <openssl/ssl.h>
#include <openssl/err.h>

#define SERVER "imap.gmail.com"
#define PORT 993
#define BUFSIZE 1024

int main() {
  int sock;
  struct sockaddr_in server;
  SSL_CTX *ctx;
  SSL *ssl;
  char buf[BUFSIZE];
  int n;

  // create a TCP socket
  sock = socket(AF_INET, SOCK_STREAM, 0);
  if (sock < 0) {
    perror("socket");
    exit(1);
  }

  // set up the server address
  server.sin_family = AF_INET;
  server.sin_port = htons(PORT);
  server.sin_addr.s_addr = inet_addr(SERVER);

  // connect to the server
  if (connect(sock, (struct sockaddr *)&server, sizeof(server)) < 0) {
    perror("connect");
    exit(1);
  }

  // set up SSL/TLS
  ctx = SSL_CTX_new(SSLv23_client_method());
  if (ctx == NULL) {
    perror("SSL_CTX_new");
    exit(1);
  }

  ssl = SSL_new(ctx);
  if (ssl == NULL) {
    perror("SSL_new");
    exit(1);
  }

  if (SSL_set_fd(ssl, sock) == 0) {
    perror("SSL_set_fd");
    exit(1);
  }

  if (SSL_connect(ssl) == -1) {
    perror("SSL_connect");
    exit(1);
  }

  // send the IMAP command
  printf("Sending IMAP command\n");
  n = SSL_write(ssl, "a001 CAPABILITY\r\n", strlen("a001 CAPABILITY\r\n"));
  if (n < 0) {
    perror("SSL_write");
    exit(1);
  }

  // receive the IMAP response
  printf("Receiving IMAP response\n");
  n = SSL_read(ssl, buf, BUFSIZE);
  if (n < 0) {
    perror("SSL_read");
    exit(1);
  }

  printf("Received response: %s\n", buf);

  // close the SSL connection
  SSL_shutdown(ssl);
  SSL_free(ssl);
  SSL_CTX_free(ctx);

  // close the socket
  close(sock);

  return 0;
}