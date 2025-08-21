//GEMINI-pro DATASET v1.0 Category: Building a SMTP Client ; Style: relaxed
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <unistd.h>

#define SMTP_PORT 25

int main() {
  // Create a socket
  int sockfd = socket(AF_INET, SOCK_STREAM, 0);
  if (sockfd < 0) {
    perror("socket");
    exit(EXIT_FAILURE);
  }

  // Connect to the SMTP server
  struct sockaddr_in server_addr;
  memset(&server_addr, 0, sizeof(server_addr));
  server_addr.sin_family = AF_INET;
  server_addr.sin_port = htons(SMTP_PORT);
  server_addr.sin_addr.s_addr = inet_addr("127.0.0.1");
  if (connect(sockfd, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
    perror("connect");
    exit(EXIT_FAILURE);
  }

  // Send the HELO command
  char *helo_cmd = "HELO localhost\r\n";
  if (send(sockfd, helo_cmd, strlen(helo_cmd), 0) < 0) {
    perror("send");
    exit(EXIT_FAILURE);
  }

  // Receive the response from the SMTP server
  char buffer[1024];
  if (recv(sockfd, buffer, sizeof(buffer), 0) < 0) {
    perror("recv");
    exit(EXIT_FAILURE);
  }

  // Print the response
  printf("%s\n", buffer);

  // Send the MAIL FROM command
  char *mail_from_cmd = "MAIL FROM: <sender@localhost>\r\n";
  if (send(sockfd, mail_from_cmd, strlen(mail_from_cmd), 0) < 0) {
    perror("send");
    exit(EXIT_FAILURE);
  }

  // Receive the response from the SMTP server
  if (recv(sockfd, buffer, sizeof(buffer), 0) < 0) {
    perror("recv");
    exit(EXIT_FAILURE);
  }

  // Print the response
  printf("%s\n", buffer);

  // Send the RCPT TO command
  char *rcpt_to_cmd = "RCPT TO: <recipient@localhost>\r\n";
  if (send(sockfd, rcpt_to_cmd, strlen(rcpt_to_cmd), 0) < 0) {
    perror("send");
    exit(EXIT_FAILURE);
  }

  // Receive the response from the SMTP server
  if (recv(sockfd, buffer, sizeof(buffer), 0) < 0) {
    perror("recv");
    exit(EXIT_FAILURE);
  }

  // Print the response
  printf("%s\n", buffer);

  // Send the DATA command
  char *data_cmd = "DATA\r\n";
  if (send(sockfd, data_cmd, strlen(data_cmd), 0) < 0) {
    perror("send");
    exit(EXIT_FAILURE);
  }

  // Receive the response from the SMTP server
  if (recv(sockfd, buffer, sizeof(buffer), 0) < 0) {
    perror("recv");
    exit(EXIT_FAILURE);
  }

  // Print the response
  printf("%s\n", buffer);

  // Send the email message
  char *email_message = "Subject: Hello from localhost\r\n\r\nThis is a test email message.\r\n";
  if (send(sockfd, email_message, strlen(email_message), 0) < 0) {
    perror("send");
    exit(EXIT_FAILURE);
  }

  // Send the QUIT command
  char *quit_cmd = "QUIT\r\n";
  if (send(sockfd, quit_cmd, strlen(quit_cmd), 0) < 0) {
    perror("send");
    exit(EXIT_FAILURE);
  }

  // Close the socket
  close(sockfd);

  return EXIT_SUCCESS;
}