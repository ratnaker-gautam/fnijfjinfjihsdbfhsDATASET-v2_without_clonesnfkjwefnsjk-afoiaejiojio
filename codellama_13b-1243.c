//Code Llama-13B DATASET v1.0 Category: Building a SMTP Client ; Style: Ada Lovelace
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define MAX_BUF_LEN 1024
#define SMTP_PORT 25
#define MAX_RESP_LEN 1024

int main(int argc, char *argv[]) {
  char *smtp_server = "smtp.example.com";
  char *from_addr = "sender@example.com";
  char *to_addr = "recipient@example.com";
  char *subject = "Hello from SMTP client";
  char *body = "This is a test message from the SMTP client.";

  // Create socket
  int sock = socket(AF_INET, SOCK_STREAM, 0);
  if (sock < 0) {
    perror("socket");
    exit(1);
  }

  // Set up address struct
  struct sockaddr_in addr;
  addr.sin_family = AF_INET;
  addr.sin_port = htons(SMTP_PORT);
  addr.sin_addr.s_addr = inet_addr(smtp_server);

  // Connect to SMTP server
  if (connect(sock, (struct sockaddr *)&addr, sizeof(addr)) < 0) {
    perror("connect");
    exit(1);
  }

  // Send HELO command
  char cmd[MAX_BUF_LEN];
  snprintf(cmd, MAX_BUF_LEN, "HELO %s\r\n", smtp_server);
  if (send(sock, cmd, strlen(cmd), 0) < 0) {
    perror("send");
    exit(1);
  }

  // Send FROM command
  snprintf(cmd, MAX_BUF_LEN, "FROM:<%s>\r\n", from_addr);
  if (send(sock, cmd, strlen(cmd), 0) < 0) {
    perror("send");
    exit(1);
  }

  // Send TO command
  snprintf(cmd, MAX_BUF_LEN, "TO:<%s>\r\n", to_addr);
  if (send(sock, cmd, strlen(cmd), 0) < 0) {
    perror("send");
    exit(1);
  }

  // Send SUBJECT command
  snprintf(cmd, MAX_BUF_LEN, "SUBJECT:%s\r\n", subject);
  if (send(sock, cmd, strlen(cmd), 0) < 0) {
    perror("send");
    exit(1);
  }

  // Send message body
  snprintf(cmd, MAX_BUF_LEN, "%s\r\n", body);
  if (send(sock, cmd, strlen(cmd), 0) < 0) {
    perror("send");
    exit(1);
  }

  // Send QUIT command
  snprintf(cmd, MAX_BUF_LEN, "QUIT\r\n");
  if (send(sock, cmd, strlen(cmd), 0) < 0) {
    perror("send");
    exit(1);
  }

  // Close socket
  close(sock);

  return 0;
}