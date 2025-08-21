//Gemma-7B DATASET v1.0 Category: Building a SMTP Client ; Style: scalable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <netinet/tcp.h>

#define MAX_BUFFER_SIZE 1024

typedef struct ClientContext {
  int sockfd;
  char *hostname;
  char *username;
  char *password;
  char *message;
} ClientContext;

void send_mail(ClientContext *ctx) {
  char buffer[MAX_BUFFER_SIZE];
  char *msg_start = ctx->message;
  int msg_len = strlen(msg_start);

  sprintf(buffer, "MAIL FROM %s@%s TO %s@%s SUBJECT %s\r\n\r\n%s", ctx->username, ctx->hostname, "recipient@example.com", ctx->hostname, "Test Email", msg_start);

  int len = strlen(buffer);
  send(ctx->sockfd, buffer, len, 0);

  memset(buffer, 0, MAX_BUFFER_SIZE);

  sprintf(buffer, "DATA\r\n\r\n%s", msg_len);
  send(ctx->sockfd, buffer, strlen(buffer), 0);

  recv(ctx->sockfd, buffer, MAX_BUFFER_SIZE, 0);

  if (strcmp(buffer, "OK") == 0) {
    send(ctx->sockfd, "QUIT\r\n", strlen("QUIT\r\n"), 0);
  }
}

int main() {
  ClientContext ctx;

  ctx.sockfd = socket(AF_INET, SOCK_STREAM, 0);
  connect(ctx.sockfd, (struct sockaddr *)"localhost:25", sizeof(struct sockaddr));

  ctx.hostname = "localhost";
  ctx.username = "sender@localhost";
  ctx.password = "secret";
  ctx.message = "This is a test email";

  send_mail(&ctx);

  close(ctx.sockfd);

  return 0;
}