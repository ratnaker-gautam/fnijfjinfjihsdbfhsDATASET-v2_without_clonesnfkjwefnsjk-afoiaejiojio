//GEMINI-pro DATASET v1.0 Category: Building a SMTP Client ; Style: mathematical
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <netdb.h>

#define SMTP_PORT 25

int main(int argc, char *argv[]) {
  int sockfd;
  struct sockaddr_in servaddr;
  char buffer[1024];
  int n;

  if (argc < 4) {
    fprintf(stderr, "Usage: %s <server> <user> <password>\n", argv[0]);
    exit(1);
  }

  // Create a socket
  sockfd = socket(AF_INET, SOCK_STREAM, 0);
  if (sockfd == -1) {
    perror("socket");
    exit(1);
  }

  // Set up the server address
  memset(&servaddr, 0, sizeof(servaddr));
  servaddr.sin_family = AF_INET;
  servaddr.sin_port = htons(SMTP_PORT);
  servaddr.sin_addr.s_addr = inet_addr(argv[1]);

  // Connect to the server
  if (connect(sockfd, (struct sockaddr *)&servaddr, sizeof(servaddr)) == -1) {
    perror("connect");
    exit(1);
  }

  // Receive the banner
  n = read(sockfd, buffer, sizeof(buffer));
  if (n == -1) {
    perror("read");
    exit(1);
  }
  printf("%s", buffer);

  // Send the HELO command
  snprintf(buffer, sizeof(buffer), "HELO %s\r\n", argv[2]);
  n = write(sockfd, buffer, strlen(buffer));
  if (n == -1) {
    perror("write");
    exit(1);
  }

  // Receive the response
  n = read(sockfd, buffer, sizeof(buffer));
  if (n == -1) {
    perror("read");
    exit(1);
  }
  printf("%s", buffer);

  // Send the AUTH LOGIN command
  snprintf(buffer, sizeof(buffer), "AUTH LOGIN\r\n");
  n = write(sockfd, buffer, strlen(buffer));
  if (n == -1) {
    perror("write");
    exit(1);
  }

  // Receive the response
  n = read(sockfd, buffer, sizeof(buffer));
  if (n == -1) {
    perror("read");
    exit(1);
  }
  printf("%s", buffer);

  // Send the base64-encoded username
  snprintf(buffer, sizeof(buffer), "%s\r\n", argv[3]);
  n = write(sockfd, buffer, strlen(buffer));
  if (n == -1) {
    perror("write");
    exit(1);
  }

  // Receive the response
  n = read(sockfd, buffer, sizeof(buffer));
  if (n == -1) {
    perror("read");
    exit(1);
  }
  printf("%s", buffer);

  // Send the base64-encoded password
  snprintf(buffer, sizeof(buffer), "%s\r\n", argv[4]);
  n = write(sockfd, buffer, strlen(buffer));
  if (n == -1) {
    perror("write");
    exit(1);
  }

  // Receive the response
  n = read(sockfd, buffer, sizeof(buffer));
  if (n == -1) {
    perror("read");
    exit(1);
  }
  printf("%s", buffer);

  // Send the MAIL FROM command
  snprintf(buffer, sizeof(buffer), "MAIL FROM: <%s>\r\n", argv[5]);
  n = write(sockfd, buffer, strlen(buffer));
  if (n == -1) {
    perror("write");
    exit(1);
  }

  // Receive the response
  n = read(sockfd, buffer, sizeof(buffer));
  if (n == -1) {
    perror("read");
    exit(1);
  }
  printf("%s", buffer);

  // Send the RCPT TO command
  snprintf(buffer, sizeof(buffer), "RCPT TO: <%s>\r\n", argv[6]);
  n = write(sockfd, buffer, strlen(buffer));
  if (n == -1) {
    perror("write");
    exit(1);
  }

  // Receive the response
  n = read(sockfd, buffer, sizeof(buffer));
  if (n == -1) {
    perror("read");
    exit(1);
  }
  printf("%s", buffer);

  // Send the DATA command
  snprintf(buffer, sizeof(buffer), "DATA\r\n");
  n = write(sockfd, buffer, strlen(buffer));
  if (n == -1) {
    perror("write");
    exit(1);
  }

  // Receive the response
  n = read(sockfd, buffer, sizeof(buffer));
  if (n == -1) {
    perror("read");
    exit(1);
  }
  printf("%s", buffer);

  // Send the email body
  snprintf(buffer, sizeof(buffer), "From: %s\r\n", argv[5]);
  n = write(sockfd, buffer, strlen(buffer));
  if (n == -1) {
    perror("write");
    exit(1);
  }

  snprintf(buffer, sizeof(buffer), "To: %s\r\n", argv[6]);
  n = write(sockfd, buffer, strlen(buffer));
  if (n == -1) {
    perror("write");
    exit(1);
  }

  snprintf(buffer, sizeof(buffer), "Subject: %s\r\n", argv[7]);
  n = write(sockfd, buffer, strlen(buffer));
  if (n == -1) {
    perror("write");
    exit(1);
  }

  snprintf(buffer, sizeof(buffer), "\r\n%s\r\n", argv[8]);
  n = write(sockfd, buffer, strlen(buffer));
  if (n == -1) {
    perror("write");
    exit(1);
  }

  // Send the dot to terminate the email body
  snprintf(buffer, sizeof(buffer), ".\r\n");
  n = write(sockfd, buffer, strlen(buffer));
  if (n == -1) {
    perror("write");
    exit(1);
  }

  // Receive the response
  n = read(sockfd, buffer, sizeof(buffer));
  if (n == -1) {
    perror("read");
    exit(1);
  }
  printf("%s", buffer);

  // Send the QUIT command
  snprintf(buffer, sizeof(buffer), "QUIT\r\n");
  n = write(sockfd, buffer, strlen(buffer));
  if (n == -1) {
    perror("write");
    exit(1);
  }

  // Receive the response
  n = read(sockfd, buffer, sizeof(buffer));
  if (n == -1) {
    perror("read");
    exit(1);
  }
  printf("%s", buffer);

  // Close the socket
  close(sockfd);

  return 0;
}