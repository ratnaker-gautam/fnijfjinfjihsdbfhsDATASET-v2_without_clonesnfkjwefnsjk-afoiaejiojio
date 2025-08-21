//GEMINI-pro DATASET v1.0 Category: Email Client ; Style: realistic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <arpa/inet.h>

int main() {
  int sockfd;
  struct sockaddr_in servaddr;
  char buffer[1024];

  // Create a socket
  sockfd = socket(AF_INET, SOCK_STREAM, 0);
  if (sockfd == -1) {
    perror("socket");
    exit(1);
  }

  // Set the server address
  bzero(&servaddr, sizeof(servaddr));
  servaddr.sin_family = AF_INET;
  servaddr.sin_port = htons(25);
  servaddr.sin_addr.s_addr = inet_addr("127.0.0.1");

  // Connect to the server
  if (connect(sockfd, (struct sockaddr *)&servaddr, sizeof(servaddr)) == -1) {
    perror("connect");
    exit(1);
  }

  // Send the HELO command
  strcpy(buffer, "HELO example.com\r\n");
  if (send(sockfd, buffer, strlen(buffer), 0) == -1) {
    perror("send");
    exit(1);
  }

  // Receive the server response
  if (recv(sockfd, buffer, sizeof(buffer), 0) == -1) {
    perror("recv");
    exit(1);
  }

  // Print the server response
  printf("%s", buffer);

  // Send the MAIL FROM command
  strcpy(buffer, "MAIL FROM: <sender@example.com>\r\n");
  if (send(sockfd, buffer, strlen(buffer), 0) == -1) {
    perror("send");
    exit(1);
  }

  // Receive the server response
  if (recv(sockfd, buffer, sizeof(buffer), 0) == -1) {
    perror("recv");
    exit(1);
  }

  // Print the server response
  printf("%s", buffer);

  // Send the RCPT TO command
  strcpy(buffer, "RCPT TO: <recipient@example.com>\r\n");
  if (send(sockfd, buffer, strlen(buffer), 0) == -1) {
    perror("send");
    exit(1);
  }

  // Receive the server response
  if (recv(sockfd, buffer, sizeof(buffer), 0) == -1) {
    perror("recv");
    exit(1);
  }

  // Print the server response
  printf("%s", buffer);

  // Send the DATA command
  strcpy(buffer, "DATA\r\n");
  if (send(sockfd, buffer, strlen(buffer), 0) == -1) {
    perror("send");
    exit(1);
  }

  // Receive the server response
  if (recv(sockfd, buffer, sizeof(buffer), 0) == -1) {
    perror("recv");
    exit(1);
  }

  // Print the server response
  printf("%s", buffer);

  // Send the email body
  strcpy(buffer, "Hello world!\r\n.\r\n");
  if (send(sockfd, buffer, strlen(buffer), 0) == -1) {
    perror("send");
    exit(1);
  }

  // Receive the server response
  if (recv(sockfd, buffer, sizeof(buffer), 0) == -1) {
    perror("recv");
    exit(1);
  }

  // Print the server response
  printf("%s", buffer);

  // Send the QUIT command
  strcpy(buffer, "QUIT\r\n");
  if (send(sockfd, buffer, strlen(buffer), 0) == -1) {
    perror("send");
    exit(1);
  }

  // Close the socket
  close(sockfd);

  return 0;
}