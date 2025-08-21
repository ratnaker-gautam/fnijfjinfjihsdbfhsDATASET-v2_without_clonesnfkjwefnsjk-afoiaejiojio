//GEMINI-pro DATASET v1.0 Category: Email Client ; Style: artistic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define SMTP_PORT 25

int main() {
  int sockfd, n;
  struct sockaddr_in servaddr;
  char buffer[1024];

  // Create a socket
  sockfd = socket(AF_INET, SOCK_STREAM, 0);
  if (sockfd == -1) {
    perror("socket() failed");
    exit(EXIT_FAILURE);
  }

  // Set up the server address
  memset(&servaddr, 0, sizeof(servaddr));
  servaddr.sin_family = AF_INET;
  servaddr.sin_port = htons(SMTP_PORT);
  servaddr.sin_addr.s_addr = inet_addr("127.0.0.1");

  // Connect to the server
  if (connect(sockfd, (struct sockaddr *)&servaddr, sizeof(servaddr)) == -1) {
    perror("connect() failed");
    exit(EXIT_FAILURE);
  }

  // Send the HELO command
  strcpy(buffer, "HELO localhost\r\n");
  if (send(sockfd, buffer, strlen(buffer), 0) == -1) {
    perror("send() failed");
    exit(EXIT_FAILURE);
  }

  // Receive the response from the server
  if (recv(sockfd, buffer, sizeof(buffer), 0) == -1) {
    perror("recv() failed");
    exit(EXIT_FAILURE);
  }

  // Print the response from the server
  printf("%s", buffer);

  // Send the MAIL FROM command
  strcpy(buffer, "MAIL FROM: <sender@localhost>\r\n");
  if (send(sockfd, buffer, strlen(buffer), 0) == -1) {
    perror("send() failed");
    exit(EXIT_FAILURE);
  }

  // Receive the response from the server
  if (recv(sockfd, buffer, sizeof(buffer), 0) == -1) {
    perror("recv() failed");
    exit(EXIT_FAILURE);
  }

  // Print the response from the server
  printf("%s", buffer);

  // Send the RCPT TO command
  strcpy(buffer, "RCPT TO: <recipient@localhost>\r\n");
  if (send(sockfd, buffer, strlen(buffer), 0) == -1) {
    perror("send() failed");
    exit(EXIT_FAILURE);
  }

  // Receive the response from the server
  if (recv(sockfd, buffer, sizeof(buffer), 0) == -1) {
    perror("recv() failed");
    exit(EXIT_FAILURE);
  }

  // Print the response from the server
  printf("%s", buffer);

  // Send the DATA command
  strcpy(buffer, "DATA\r\n");
  if (send(sockfd, buffer, strlen(buffer), 0) == -1) {
    perror("send() failed");
    exit(EXIT_FAILURE);
  }

  // Receive the response from the server
  if (recv(sockfd, buffer, sizeof(buffer), 0) == -1) {
    perror("recv() failed");
    exit(EXIT_FAILURE);
  }

  // Print the response from the server
  printf("%s", buffer);

  // Send the email message
  strcpy(buffer, "Subject: Test email\r\n\r\nThis is a test email.\r\n.\r\n");
  if (send(sockfd, buffer, strlen(buffer), 0) == -1) {
    perror("send() failed");
    exit(EXIT_FAILURE);
  }

  // Receive the response from the server
  if (recv(sockfd, buffer, sizeof(buffer), 0) == -1) {
    perror("recv() failed");
    exit(EXIT_FAILURE);
  }

  // Print the response from the server
  printf("%s", buffer);

  // Send the QUIT command
  strcpy(buffer, "QUIT\r\n");
  if (send(sockfd, buffer, strlen(buffer), 0) == -1) {
    perror("send() failed");
    exit(EXIT_FAILURE);
  }

  // Close the socket
  close(sockfd);

  return 0;
}