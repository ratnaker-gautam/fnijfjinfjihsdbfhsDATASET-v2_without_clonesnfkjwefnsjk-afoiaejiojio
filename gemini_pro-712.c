//GEMINI-pro DATASET v1.0 Category: Building a SMTP Client ; Style: scalable
#include <arpa/inet.h>
#include <netinet/in.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <sys/types.h>
#include <unistd.h>

#define SMTP_PORT 25

int main() {
  int server_fd;
  struct sockaddr_in server_addr;
  char buffer[1024];

  // Create a socket
  if ((server_fd = socket(AF_INET, SOCK_STREAM, 0)) < 0) {
    perror("socket");
    exit(1);
  }

  // Set up the server address
  memset(&server_addr, 0, sizeof(server_addr));
  server_addr.sin_family = AF_INET;
  server_addr.sin_port = htons(SMTP_PORT);
  server_addr.sin_addr.s_addr = inet_addr("127.0.0.1");

  // Connect to the server
  if (connect(server_fd, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
    perror("connect");
    exit(1);
  }

  // Send the EHLO command
  snprintf(buffer, sizeof(buffer), "EHLO localhost\r\n");
  if (send(server_fd, buffer, strlen(buffer), 0) < 0) {
    perror("send");
    exit(1);
  }

  // Receive the server response
  if (recv(server_fd, buffer, sizeof(buffer), 0) < 0) {
    perror("recv");
    exit(1);
  }

  // Send the MAIL FROM command
  snprintf(buffer, sizeof(buffer), "MAIL FROM: <sender@example.com>\r\n");
  if (send(server_fd, buffer, strlen(buffer), 0) < 0) {
    perror("send");
    exit(1);
  }

  // Receive the server response
  if (recv(server_fd, buffer, sizeof(buffer), 0) < 0) {
    perror("recv");
    exit(1);
  }

  // Send the RCPT TO command
  snprintf(buffer, sizeof(buffer), "RCPT TO: <recipient@example.com>\r\n");
  if (send(server_fd, buffer, strlen(buffer), 0) < 0) {
    perror("send");
    exit(1);
  }

  // Receive the server response
  if (recv(server_fd, buffer, sizeof(buffer), 0) < 0) {
    perror("recv");
    exit(1);
  }

  // Send the DATA command
  snprintf(buffer, sizeof(buffer), "DATA\r\n");
  if (send(server_fd, buffer, strlen(buffer), 0) < 0) {
    perror("send");
    exit(1);
  }

  // Receive the server response
  if (recv(server_fd, buffer, sizeof(buffer), 0) < 0) {
    perror("recv");
    exit(1);
  }

  // Send the email body
  snprintf(buffer, sizeof(buffer), "This is the email body.\r\n");
  if (send(server_fd, buffer, strlen(buffer), 0) < 0) {
    perror("send");
    exit(1);
  }

  // Send the QUIT command
  snprintf(buffer, sizeof(buffer), "QUIT\r\n");
  if (send(server_fd, buffer, strlen(buffer), 0) < 0) {
    perror("send");
    exit(1);
  }

  // Close the socket
  close(server_fd);

  return 0;
}