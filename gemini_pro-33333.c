//GEMINI-pro DATASET v1.0 Category: Building a SMTP Client ; Style: retro
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <netdb.h>

#define SMTP_PORT 25

int main(int argc, char *argv[]) {
  int sockfd, n;
  struct sockaddr_in serv_addr;
  char buffer[256];

  if (argc < 4) {
    fprintf(stderr, "Usage: %s <server IP> <sender email> <recipient email>\n", argv[0]);
    exit(1);
  }

  // Create a socket
  sockfd = socket(AF_INET, SOCK_STREAM, 0);
  if (sockfd < 0) {
    perror("socket");
    exit(1);
  }

  // Get the server address
  memset(&serv_addr, 0, sizeof(serv_addr));
  serv_addr.sin_family = AF_INET;
  serv_addr.sin_port = htons(SMTP_PORT);
  if (inet_pton(AF_INET, argv[1], &serv_addr.sin_addr) <= 0) {
    perror("inet_pton");
    exit(1);
  }

  // Connect to the server
  if (connect(sockfd, (struct sockaddr *) &serv_addr, sizeof(serv_addr)) < 0) {
    perror("connect");
    exit(1);
  }

  // Receive the welcome message
  memset(buffer, 0, sizeof(buffer));
  if (recv(sockfd, buffer, sizeof(buffer), 0) < 0) {
    perror("recv");
    exit(1);
  }
  printf("%s\n", buffer);

  // Send the HELO command
  memset(buffer, 0, sizeof(buffer));
  sprintf(buffer, "HELO %s\r\n", argv[0]);
  if (send(sockfd, buffer, strlen(buffer), 0) < 0) {
    perror("send");
    exit(1);
  }

  // Receive the HELO response
  memset(buffer, 0, sizeof(buffer));
  if (recv(sockfd, buffer, sizeof(buffer), 0) < 0) {
    perror("recv");
    exit(1);
  }
  printf("%s\n", buffer);

  // Send the MAIL FROM command
  memset(buffer, 0, sizeof(buffer));
  sprintf(buffer, "MAIL FROM: <%s>\r\n", argv[2]);
  if (send(sockfd, buffer, strlen(buffer), 0) < 0) {
    perror("send");
    exit(1);
  }

  // Receive the MAIL FROM response
  memset(buffer, 0, sizeof(buffer));
  if (recv(sockfd, buffer, sizeof(buffer), 0) < 0) {
    perror("recv");
    exit(1);
  }
  printf("%s\n", buffer);

  // Send the RCPT TO command
  memset(buffer, 0, sizeof(buffer));
  sprintf(buffer, "RCPT TO: <%s>\r\n", argv[3]);
  if (send(sockfd, buffer, strlen(buffer), 0) < 0) {
    perror("send");
    exit(1);
  }

  // Receive the RCPT TO response
  memset(buffer, 0, sizeof(buffer));
  if (recv(sockfd, buffer, sizeof(buffer), 0) < 0) {
    perror("recv");
    exit(1);
  }
  printf("%s\n", buffer);

  // Send the DATA command
  memset(buffer, 0, sizeof(buffer));
  strcpy(buffer, "DATA\r\n");
  if (send(sockfd, buffer, strlen(buffer), 0) < 0) {
    perror("send");
    exit(1);
  }

  // Receive the DATA response
  memset(buffer, 0, sizeof(buffer));
  if (recv(sockfd, buffer, sizeof(buffer), 0) < 0) {
    perror("recv");
    exit(1);
  }
  printf("%s\n", buffer);

  // Send the email body
  memset(buffer, 0, sizeof(buffer));
  strcpy(buffer, "This is a test email.\r\n");
  if (send(sockfd, buffer, strlen(buffer), 0) < 0) {
    perror("send");
    exit(1);
  }

  // Send the end of the email body
  memset(buffer, 0, sizeof(buffer));
  strcpy(buffer, ".\r\n");
  if (send(sockfd, buffer, strlen(buffer), 0) < 0) {
    perror("send");
    exit(1);
  }

  // Receive the end of the DATA response
  memset(buffer, 0, sizeof(buffer));
  if (recv(sockfd, buffer, sizeof(buffer), 0) < 0) {
    perror("recv");
    exit(1);
  }
  printf("%s\n", buffer);

  // Send the QUIT command
  memset(buffer, 0, sizeof(buffer));
  strcpy(buffer, "QUIT\r\n");
  if (send(sockfd, buffer, strlen(buffer), 0) < 0) {
    perror("send");
    exit(1);
  }

  // Receive the QUIT response
  memset(buffer, 0, sizeof(buffer));
  if (recv(sockfd, buffer, sizeof(buffer), 0) < 0) {
    perror("recv");
    exit(1);
  }
  printf("%s\n", buffer);

  // Close the socket
  close(sockfd);

  return 0;
}