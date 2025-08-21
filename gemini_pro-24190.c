//GEMINI-pro DATASET v1.0 Category: Email Client ; Style: unmistakable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <netdb.h>
#include <sys/socket.h>
#include <sys/types.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define PORT 25

int main() {
  int sockfd, n;
  struct sockaddr_in serv_addr;
  char buffer[1024];

  // Create a socket
  sockfd = socket(AF_INET, SOCK_STREAM, 0);
  if (sockfd < 0) {
    perror("Error creating socket");
    exit(1);
  }

  // Set up the server address
  serv_addr.sin_family = AF_INET;
  serv_addr.sin_port = htons(PORT);
  serv_addr.sin_addr.s_addr = inet_addr("127.0.0.1");

  // Connect to the server
  if (connect(sockfd, (struct sockaddr *)&serv_addr, sizeof(serv_addr)) < 0) {
    perror("Error connecting to server");
    exit(1);
  }

  // Send a HELO command
  strcpy(buffer, "HELO localhost\r\n");
  n = write(sockfd, buffer, strlen(buffer));
  if (n < 0) {
    perror("Error sending HELO command");
    exit(1);
  }

  // Receive the server's response
  n = read(sockfd, buffer, 1023);
  if (n < 0) {
    perror("Error receiving server response");
    exit(1);
  }
  printf("%s", buffer);

  // Send a MAIL FROM command
  strcpy(buffer, "MAIL FROM: <sender@localhost>\r\n");
  n = write(sockfd, buffer, strlen(buffer));
  if (n < 0) {
    perror("Error sending MAIL FROM command");
    exit(1);
  }

  // Receive the server's response
  n = read(sockfd, buffer, 1023);
  if (n < 0) {
    perror("Error receiving server response");
    exit(1);
  }
  printf("%s", buffer);

  // Send a RCPT TO command
  strcpy(buffer, "RCPT TO: <recipient@localhost>\r\n");
  n = write(sockfd, buffer, strlen(buffer));
  if (n < 0) {
    perror("Error sending RCPT TO command");
    exit(1);
  }

  // Receive the server's response
  n = read(sockfd, buffer, 1023);
  if (n < 0) {
    perror("Error receiving server response");
    exit(1);
  }
  printf("%s", buffer);

  // Send a DATA command
  strcpy(buffer, "DATA\r\n");
  n = write(sockfd, buffer, strlen(buffer));
  if (n < 0) {
    perror("Error sending DATA command");
    exit(1);
  }

  // Receive the server's response
  n = read(sockfd, buffer, 1023);
  if (n < 0) {
    perror("Error receiving server response");
    exit(1);
  }
  printf("%s", buffer);

  // Send the email body
  strcpy(buffer, "Subject: Test email\r\n\r\nThis is a test email.\r\n.\r\n");
  n = write(sockfd, buffer, strlen(buffer));
  if (n < 0) {
    perror("Error sending email body");
    exit(1);
  }

  // Receive the server's response
  n = read(sockfd, buffer, 1023);
  if (n < 0) {
    perror("Error receiving server response");
    exit(1);
  }
  printf("%s", buffer);

  // Send a QUIT command
  strcpy(buffer, "QUIT\r\n");
  n = write(sockfd, buffer, strlen(buffer));
  if (n < 0) {
    perror("Error sending QUIT command");
    exit(1);
  }

  // Close the socket
  close(sockfd);

  return 0;
}