//GEMINI-pro DATASET v1.0 Category: Building a SMTP Client ; Style: cheerful
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include <arpa/inet.h>
#include <netinet/in.h>
#include <sys/socket.h>

#define SMTP_PORT 25

int main(int argc, char **argv) {
  if (argc != 4) {
    fprintf(stderr, "Usage: %s <recipient> <subject> <message>\n", argv[0]);
    return EXIT_FAILURE;
  }

  // Get the recipient's email address.
  const char *recipient = argv[1];

  // Get the email's subject.
  const char *subject = argv[2];

  // Get the email's message.
  const char *message = argv[3];

  // Create a socket for communicating with the SMTP server.
  int sockfd = socket(AF_INET, SOCK_STREAM, 0);
  if (sockfd == -1) {
    perror("socket");
    return EXIT_FAILURE;
  }

  // Connect to the SMTP server.
  struct sockaddr_in server_address;
  memset(&server_address, 0, sizeof(server_address));
  server_address.sin_family = AF_INET;
  server_address.sin_port = htons(SMTP_PORT);
  server_address.sin_addr.s_addr = inet_addr("127.0.0.1");
  if (connect(sockfd, (struct sockaddr *)&server_address, sizeof(server_address)) == -1) {
    perror("connect");
    return EXIT_FAILURE;
  }

  // Receive the server's greeting.
  char buffer[1024];
  if (recv(sockfd, buffer, sizeof(buffer), 0) == -1) {
    perror("recv");
    return EXIT_FAILURE;
  }

  // Send the HELO command.
  snprintf(buffer, sizeof(buffer), "HELO localhost\r\n");
  if (send(sockfd, buffer, strlen(buffer), 0) == -1) {
    perror("send");
    return EXIT_FAILURE;
  }

  // Receive the server's response to the HELO command.
  if (recv(sockfd, buffer, sizeof(buffer), 0) == -1) {
    perror("recv");
    return EXIT_FAILURE;
  }

  // Send the MAIL FROM command.
  snprintf(buffer, sizeof(buffer), "MAIL FROM: <sender@localhost>\r\n");
  if (send(sockfd, buffer, strlen(buffer), 0) == -1) {
    perror("send");
    return EXIT_FAILURE;
  }

  // Receive the server's response to the MAIL FROM command.
  if (recv(sockfd, buffer, sizeof(buffer), 0) == -1) {
    perror("recv");
    return EXIT_FAILURE;
  }

  // Send the RCPT TO command.
  snprintf(buffer, sizeof(buffer), "RCPT TO: <%s>\r\n", recipient);
  if (send(sockfd, buffer, strlen(buffer), 0) == -1) {
    perror("send");
    return EXIT_FAILURE;
  }

  // Receive the server's response to the RCPT TO command.
  if (recv(sockfd, buffer, sizeof(buffer), 0) == -1) {
    perror("recv");
    return EXIT_FAILURE;
  }

  // Send the DATA command.
  snprintf(buffer, sizeof(buffer), "DATA\r\n");
  if (send(sockfd, buffer, strlen(buffer), 0) == -1) {
    perror("send");
    return EXIT_FAILURE;
  }

  // Receive the server's response to the DATA command.
  if (recv(sockfd, buffer, sizeof(buffer), 0) == -1) {
    perror("recv");
    return EXIT_FAILURE;
  }

  // Send the email's subject.
  snprintf(buffer, sizeof(buffer), "Subject: %s\r\n", subject);
  if (send(sockfd, buffer, strlen(buffer), 0) == -1) {
    perror("send");
    return EXIT_FAILURE;
  }

  // Send the email's message.
  snprintf(buffer, sizeof(buffer), "%s\r\n", message);
  if (send(sockfd, buffer, strlen(buffer), 0) == -1) {
    perror("send");
    return EXIT_FAILURE;
  }

  // Send the dot (.) to indicate the end of the email.
  snprintf(buffer, sizeof(buffer), ".\r\n");
  if (send(sockfd, buffer, strlen(buffer), 0) == -1) {
    perror("send");
    return EXIT_FAILURE;
  }

  // Receive the server's response to the dot.
  if (recv(sockfd, buffer, sizeof(buffer), 0) == -1) {
    perror("recv");
    return EXIT_FAILURE;
  }

  // Send the QUIT command.
  snprintf(buffer, sizeof(buffer), "QUIT\r\n");
  if (send(sockfd, buffer, strlen(buffer), 0) == -1) {
    perror("send");
    return EXIT_FAILURE;
  }

  // Receive the server's response to the QUIT command.
  if (recv(sockfd, buffer, sizeof(buffer), 0) == -1) {
    perror("recv");
    return EXIT_FAILURE;
  }

  // Close the socket.
  close(sockfd);

  return EXIT_SUCCESS;
}