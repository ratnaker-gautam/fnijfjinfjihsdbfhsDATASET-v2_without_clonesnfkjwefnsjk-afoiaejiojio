//Code Llama-13B DATASET v1.0 Category: Building a SMTP Client ; Style: energetic
/*
 * SMTP Client in C
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <arpa/inet.h>
#include <netinet/in.h>
#include <netdb.h>

#define PORT 25
#define BUFSIZE 1024

int main(int argc, char *argv[]) {
  int sock;
  struct sockaddr_in server_addr;
  char *server_name = "smtp.gmail.com";
  char *from = "your_email@gmail.com";
  char *to = "recipient_email@gmail.com";
  char *subject = "Test Email";
  char *body = "This is a test email.";
  char buf[BUFSIZE];

  // Create socket
  sock = socket(AF_INET, SOCK_STREAM, 0);
  if (sock < 0) {
    perror("socket");
    exit(1);
  }

  // Set up server address
  memset(&server_addr, 0, sizeof(server_addr));
  server_addr.sin_family = AF_INET;
  server_addr.sin_port = htons(PORT);
  server_addr.sin_addr.s_addr = inet_addr(server_name);

  // Connect to server
  if (connect(sock, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
    perror("connect");
    exit(1);
  }

  // Send EHLO command
  snprintf(buf, BUFSIZE, "EHLO %s\r\n", server_name);
  send(sock, buf, strlen(buf), 0);

  // Send MAIL FROM command
  snprintf(buf, BUFSIZE, "MAIL FROM: <%s>\r\n", from);
  send(sock, buf, strlen(buf), 0);

  // Send RCPT TO command
  snprintf(buf, BUFSIZE, "RCPT TO: <%s>\r\n", to);
  send(sock, buf, strlen(buf), 0);

  // Send DATA command
  send(sock, "DATA\r\n", strlen("DATA\r\n"), 0);

  // Send email headers
  snprintf(buf, BUFSIZE, "From: %s\r\n", from);
  send(sock, buf, strlen(buf), 0);
  snprintf(buf, BUFSIZE, "To: %s\r\n", to);
  send(sock, buf, strlen(buf), 0);
  snprintf(buf, BUFSIZE, "Subject: %s\r\n", subject);
  send(sock, buf, strlen(buf), 0);

  // Send email body
  send(sock, body, strlen(body), 0);

  // Send QUIT command
  send(sock, "QUIT\r\n", strlen("QUIT\r\n"), 0);

  // Close socket
  close(sock);

  return 0;
}