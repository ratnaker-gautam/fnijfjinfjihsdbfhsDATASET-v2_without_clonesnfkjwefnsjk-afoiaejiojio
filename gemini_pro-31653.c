//GEMINI-pro DATASET v1.0 Category: Building a SMTP Client ; Style: energetic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define SMTP_PORT 25

int main() {
  // Create a socket for communicating with the SMTP server
  int sockfd = socket(AF_INET, SOCK_STREAM, 0);
  if (sockfd < 0) {
    perror("socket");
    exit(EXIT_FAILURE);
  }

  // Set up the address of the SMTP server
  struct sockaddr_in servaddr;
  memset(&servaddr, 0, sizeof(servaddr));
  servaddr.sin_family = AF_INET;
  servaddr.sin_port = htons(SMTP_PORT);
  servaddr.sin_addr.s_addr = inet_addr("127.0.0.1");

  // Connect to the SMTP server
  if (connect(sockfd, (struct sockaddr *)&servaddr, sizeof(servaddr)) < 0) {
    perror("connect");
    exit(EXIT_FAILURE);
  }

  // Send the HELO command to the SMTP server
  char *helo = "HELO localhost\r\n";
  if (send(sockfd, helo, strlen(helo), 0) < 0) {
    perror("send");
    exit(EXIT_FAILURE);
  }

  // Receive the response from the SMTP server
  char response[1024];
  if (recv(sockfd, response, sizeof(response), 0) < 0) {
    perror("recv");
    exit(EXIT_FAILURE);
  }

  // Check the response from the SMTP server
  if (strncmp(response, "250", 3) != 0) {
    fprintf(stderr, "Error: %s\n", response);
    exit(EXIT_FAILURE);
  }

  // Send the MAIL FROM command to the SMTP server
  char *mail_from = "MAIL FROM: <user@example.com>\r\n";
  if (send(sockfd, mail_from, strlen(mail_from), 0) < 0) {
    perror("send");
    exit(EXIT_FAILURE);
  }

  // Receive the response from the SMTP server
  if (recv(sockfd, response, sizeof(response), 0) < 0) {
    perror("recv");
    exit(EXIT_FAILURE);
  }

  // Check the response from the SMTP server
  if (strncmp(response, "250", 3) != 0) {
    fprintf(stderr, "Error: %s\n", response);
    exit(EXIT_FAILURE);
  }

  // Send the RCPT TO command to the SMTP server
  char *rcpt_to = "RCPT TO: <recipient@example.com>\r\n";
  if (send(sockfd, rcpt_to, strlen(rcpt_to), 0) < 0) {
    perror("send");
    exit(EXIT_FAILURE);
  }

  // Receive the response from the SMTP server
  if (recv(sockfd, response, sizeof(response), 0) < 0) {
    perror("recv");
    exit(EXIT_FAILURE);
  }

  // Check the response from the SMTP server
  if (strncmp(response, "250", 3) != 0) {
    fprintf(stderr, "Error: %s\n", response);
    exit(EXIT_FAILURE);
  }

  // Send the DATA command to the SMTP server
  char *data = "DATA\r\n";
  if (send(sockfd, data, strlen(data), 0) < 0) {
    perror("send");
    exit(EXIT_FAILURE);
  }

  // Receive the response from the SMTP server
  if (recv(sockfd, response, sizeof(response), 0) < 0) {
    perror("recv");
    exit(EXIT_FAILURE);
  }

  // Check the response from the SMTP server
  if (strncmp(response, "354", 3) != 0) {
    fprintf(stderr, "Error: %s\n", response);
    exit(EXIT_FAILURE);
  }

  // Send the email body to the SMTP server
  char *email_body = "This is the body of the email.\r\n";
  if (send(sockfd, email_body, strlen(email_body), 0) < 0) {
    perror("send");
    exit(EXIT_FAILURE);
  }

  // Send the QUIT command to the SMTP server
  char *quit = "QUIT\r\n";
  if (send(sockfd, quit, strlen(quit), 0) < 0) {
    perror("send");
    exit(EXIT_FAILURE);
  }

  // Close the socket connection to the SMTP server
  close(sockfd);

  return 0;
}