//Code Llama-13B DATASET v1.0 Category: Building a SMTP Client ; Style: invasive
// SMTP Client example program in C

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <netinet/in.h>
#include <sys/socket.h>
#include <arpa/inet.h>

#define PORT 25
#define BUF_SIZE 1024

int main(int argc, char *argv[]) {
  // Create a socket
  int sock = socket(AF_INET, SOCK_STREAM, 0);
  if (sock == -1) {
    perror("socket");
    exit(1);
  }

  // Connect to the SMTP server
  struct sockaddr_in server_addr;
  server_addr.sin_family = AF_INET;
  server_addr.sin_port = htons(PORT);
  inet_pton(AF_INET, "127.0.0.1", &server_addr.sin_addr);
  if (connect(sock, (struct sockaddr *)&server_addr, sizeof(server_addr)) == -1) {
    perror("connect");
    exit(1);
  }

  // Send the HELO command
  char buf[BUF_SIZE];
  snprintf(buf, BUF_SIZE, "HELO localhost\r\n");
  if (send(sock, buf, strlen(buf), 0) == -1) {
    perror("send");
    exit(1);
  }

  // Receive the server response
  if (recv(sock, buf, BUF_SIZE, 0) == -1) {
    perror("recv");
    exit(1);
  }
  printf("Server response: %s\n", buf);

  // Send the MAIL command
  snprintf(buf, BUF_SIZE, "MAIL FROM:<user@example.com>\r\n");
  if (send(sock, buf, strlen(buf), 0) == -1) {
    perror("send");
    exit(1);
  }

  // Receive the server response
  if (recv(sock, buf, BUF_SIZE, 0) == -1) {
    perror("recv");
    exit(1);
  }
  printf("Server response: %s\n", buf);

  // Send the RCPT command
  snprintf(buf, BUF_SIZE, "RCPT TO:<recipient@example.com>\r\n");
  if (send(sock, buf, strlen(buf), 0) == -1) {
    perror("send");
    exit(1);
  }

  // Receive the server response
  if (recv(sock, buf, BUF_SIZE, 0) == -1) {
    perror("recv");
    exit(1);
  }
  printf("Server response: %s\n", buf);

  // Send the DATA command
  snprintf(buf, BUF_SIZE, "DATA\r\n");
  if (send(sock, buf, strlen(buf), 0) == -1) {
    perror("send");
    exit(1);
  }

  // Receive the server response
  if (recv(sock, buf, BUF_SIZE, 0) == -1) {
    perror("recv");
    exit(1);
  }
  printf("Server response: %s\n", buf);

  // Send the message
  snprintf(buf, BUF_SIZE, "Subject: Hello from C\r\n\r\nThis is a test message from C.\r\n.\r\n");
  if (send(sock, buf, strlen(buf), 0) == -1) {
    perror("send");
    exit(1);
  }

  // Receive the server response
  if (recv(sock, buf, BUF_SIZE, 0) == -1) {
    perror("recv");
    exit(1);
  }
  printf("Server response: %s\n", buf);

  // Send the QUIT command
  snprintf(buf, BUF_SIZE, "QUIT\r\n");
  if (send(sock, buf, strlen(buf), 0) == -1) {
    perror("send");
    exit(1);
  }

  // Receive the server response
  if (recv(sock, buf, BUF_SIZE, 0) == -1) {
    perror("recv");
    exit(1);
  }
  printf("Server response: %s\n", buf);

  // Close the socket
  close(sock);

  return 0;
}