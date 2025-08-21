//GEMINI-pro DATASET v1.0 Category: Building a SMTP Client ; Style: creative
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <unistd.h>

#define SMTP_PORT 25

int main() {
  // Create a socket.
  int sock = socket(AF_INET, SOCK_STREAM, 0);
  if (sock < 0) {
    perror("socket");
    return EXIT_FAILURE;
  }

  // Connect to the SMTP server.
  struct sockaddr_in addr;
  memset(&addr, 0, sizeof(addr));
  addr.sin_family = AF_INET;
  addr.sin_port = htons(SMTP_PORT);
  addr.sin_addr.s_addr = inet_addr("127.0.0.1");
  if (connect(sock, (struct sockaddr *)&addr, sizeof(addr)) < 0) {
    perror("connect");
    return EXIT_FAILURE;
  }

  // Send the HELO command.
  char buf[1024];
  sprintf(buf, "HELO localhost\r\n");
  if (send(sock, buf, strlen(buf), 0) < 0) {
    perror("send");
    return EXIT_FAILURE;
  }

  // Receive the response from the SMTP server.
  if (recv(sock, buf, sizeof(buf), 0) < 0) {
    perror("recv");
    return EXIT_FAILURE;
  }

  // Print the response to the console.
  printf("%s", buf);

  // Send the MAIL FROM command.
  sprintf(buf, "MAIL FROM: <your@email.com>\r\n");
  if (send(sock, buf, strlen(buf), 0) < 0) {
    perror("send");
    return EXIT_FAILURE;
  }

  // Receive the response from the SMTP server.
  if (recv(sock, buf, sizeof(buf), 0) < 0) {
    perror("recv");
    return EXIT_FAILURE;
  }

  // Print the response to the console.
  printf("%s", buf);

  // Send the RCPT TO command.
  sprintf(buf, "RCPT TO: <recipient@email.com>\r\n");
  if (send(sock, buf, strlen(buf), 0) < 0) {
    perror("send");
    return EXIT_FAILURE;
  }

  // Receive the response from the SMTP server.
  if (recv(sock, buf, sizeof(buf), 0) < 0) {
    perror("recv");
    return EXIT_FAILURE;
  }

  // Print the response to the console.
  printf("%s", buf);

  // Send the DATA command.
  sprintf(buf, "DATA\r\n");
  if (send(sock, buf, strlen(buf), 0) < 0) {
    perror("send");
    return EXIT_FAILURE;
  }

  // Receive the response from the SMTP server.
  if (recv(sock, buf, sizeof(buf), 0) < 0) {
    perror("recv");
    return EXIT_FAILURE;
  }

  // Print the response to the console.
  printf("%s", buf);

  // Send the email message.
  sprintf(buf, "Hello from C!\r\n");
  if (send(sock, buf, strlen(buf), 0) < 0) {
    perror("send");
    return EXIT_FAILURE;
  }

  // Send the QUIT command.
  sprintf(buf, "QUIT\r\n");
  if (send(sock, buf, strlen(buf), 0) < 0) {
    perror("send");
    return EXIT_FAILURE;
  }

  // Receive the response from the SMTP server.
  if (recv(sock, buf, sizeof(buf), 0) < 0) {
    perror("recv");
    return EXIT_FAILURE;
  }

  // Print the response to the console.
  printf("%s", buf);

  // Close the socket.
  close(sock);

  return EXIT_SUCCESS;
}