//GEMINI-pro DATASET v1.0 Category: Building a SMTP Client ; Style: high level of detail
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <arpa/inet.h>
#include <unistd.h>

#define SMTP_PORT 25

int main() {
  // Create a socket for the SMTP connection.
  int sockfd = socket(AF_INET, SOCK_STREAM, 0);
  if (sockfd == -1) {
    perror("Could not create socket");
    return EXIT_FAILURE;
  }

  // Specify the SMTP server address and port.
  struct sockaddr_in server_addr;
  memset(&server_addr, 0, sizeof(server_addr));
  server_addr.sin_family = AF_INET;
  server_addr.sin_port = htons(SMTP_PORT);
  server_addr.sin_addr.s_addr = inet_addr("127.0.0.1");

  // Connect to the SMTP server.
  if (connect(sockfd, (struct sockaddr *)&server_addr, sizeof(server_addr)) == -1) {
    perror("Could not connect to server");
    return EXIT_FAILURE;
  }

  // Read the welcome message from the SMTP server.
  char buffer[1024];
  memset(buffer, 0, sizeof(buffer));
  if (recv(sockfd, buffer, sizeof(buffer), 0) == -1) {
    perror("Could not read welcome message");
    return EXIT_FAILURE;
  }

  // Send the HELO command to the SMTP server.
  memset(buffer, 0, sizeof(buffer));
  sprintf(buffer, "HELO %s\r\n", "localhost");
  if (send(sockfd, buffer, strlen(buffer), 0) == -1) {
    perror("Could not send HELO command");
    return EXIT_FAILURE;
  }

  // Read the response from the SMTP server.
  memset(buffer, 0, sizeof(buffer));
  if (recv(sockfd, buffer, sizeof(buffer), 0) == -1) {
    perror("Could not read response to HELO command");
    return EXIT_FAILURE;
  }

  // Send the MAIL FROM command to the SMTP server.
  memset(buffer, 0, sizeof(buffer));
  sprintf(buffer, "MAIL FROM: <sender@example.com>\r\n");
  if (send(sockfd, buffer, strlen(buffer), 0) == -1) {
    perror("Could not send MAIL FROM command");
    return EXIT_FAILURE;
  }

  // Read the response from the SMTP server.
  memset(buffer, 0, sizeof(buffer));
  if (recv(sockfd, buffer, sizeof(buffer), 0) == -1) {
    perror("Could not read response to MAIL FROM command");
    return EXIT_FAILURE;
  }

  // Send the RCPT TO command to the SMTP server.
  memset(buffer, 0, sizeof(buffer));
  sprintf(buffer, "RCPT TO: <recipient@example.com>\r\n");
  if (send(sockfd, buffer, strlen(buffer), 0) == -1) {
    perror("Could not send RCPT TO command");
    return EXIT_FAILURE;
  }

  // Read the response from the SMTP server.
  memset(buffer, 0, sizeof(buffer));
  if (recv(sockfd, buffer, sizeof(buffer), 0) == -1) {
    perror("Could not read response to RCPT TO command");
    return EXIT_FAILURE;
  }

  // Send the DATA command to the SMTP server.
  memset(buffer, 0, sizeof(buffer));
  sprintf(buffer, "DATA\r\n");
  if (send(sockfd, buffer, strlen(buffer), 0) == -1) {
    perror("Could not send DATA command");
    return EXIT_FAILURE;
  }

  // Read the response from the SMTP server.
  memset(buffer, 0, sizeof(buffer));
  if (recv(sockfd, buffer, sizeof(buffer), 0) == -1) {
    perror("Could not read response to DATA command");
    return EXIT_FAILURE;
  }

  // Send the email message to the SMTP server.
  memset(buffer, 0, sizeof(buffer));
  sprintf(buffer, "Subject: Test Email\r\n\r\nThis is a test email.\r\n");
  if (send(sockfd, buffer, strlen(buffer), 0) == -1) {
    perror("Could not send email message");
    return EXIT_FAILURE;
  }

  // Send the QUIT command to the SMTP server.
  memset(buffer, 0, sizeof(buffer));
  sprintf(buffer, "QUIT\r\n");
  if (send(sockfd, buffer, strlen(buffer), 0) == -1) {
    perror("Could not send QUIT command");
    return EXIT_FAILURE;
  }

  // Read the response from the SMTP server.
  memset(buffer, 0, sizeof(buffer));
  if (recv(sockfd, buffer, sizeof(buffer), 0) == -1) {
    perror("Could not read response to QUIT command");
    return EXIT_FAILURE;
  }

  // Close the socket connection to the SMTP server.
  close(sockfd);

  return EXIT_SUCCESS;
}