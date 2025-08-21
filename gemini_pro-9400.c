//GEMINI-pro DATASET v1.0 Category: Building a POP3 Client ; Style: thoughtful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define POP3_PORT 110

int main(int argc, char *argv[]) {
  if (argc < 3) {
    fprintf(stderr, "Usage: %s <server> <username> <password>\n", argv[0]);
    return EXIT_FAILURE;
  }

  char *server = argv[1];
  char *username = argv[2];
  char *password = argv[3];

  int sockfd = socket(AF_INET, SOCK_STREAM, 0);
  if (sockfd == -1) {
    perror("socket");
    return EXIT_FAILURE;
  }

  struct sockaddr_in servaddr;
  memset(&servaddr, 0, sizeof(servaddr));
  servaddr.sin_family = AF_INET;
  servaddr.sin_port = htons(POP3_PORT);

  if (inet_pton(AF_INET, server, &servaddr.sin_addr) <= 0) {
    perror("inet_pton");
    return EXIT_FAILURE;
  }

  if (connect(sockfd, (struct sockaddr *)&servaddr, sizeof(servaddr)) == -1) {
    perror("connect");
    return EXIT_FAILURE;
  }

  char buf[1024];

  // Receive the welcome message
  if (recv(sockfd, buf, sizeof(buf), 0) == -1) {
    perror("recv");
    return EXIT_FAILURE;
  }

  printf("%s", buf);

  // Send the USER command
  sprintf(buf, "USER %s\r\n", username);
  if (send(sockfd, buf, strlen(buf), 0) == -1) {
    perror("send");
    return EXIT_FAILURE;
  }

  // Receive the USER response
  if (recv(sockfd, buf, sizeof(buf), 0) == -1) {
    perror("recv");
    return EXIT_FAILURE;
  }

  printf("%s", buf);

  // Send the PASS command
  sprintf(buf, "PASS %s\r\n", password);
  if (send(sockfd, buf, strlen(buf), 0) == -1) {
    perror("send");
    return EXIT_FAILURE;
  }

  // Receive the PASS response
  if (recv(sockfd, buf, sizeof(buf), 0) == -1) {
    perror("recv");
    return EXIT_FAILURE;
  }

  printf("%s", buf);

  // Send the STAT command
  if (send(sockfd, "STAT\r\n", 6, 0) == -1) {
    perror("send");
    return EXIT_FAILURE;
  }

  // Receive the STAT response
  if (recv(sockfd, buf, sizeof(buf), 0) == -1) {
    perror("recv");
    return EXIT_FAILURE;
  }

  printf("%s", buf);

  // Send the LIST command
  if (send(sockfd, "LIST\r\n", 6, 0) == -1) {
    perror("send");
    return EXIT_FAILURE;
  }

  // Receive the LIST response
  while (recv(sockfd, buf, sizeof(buf), 0) > 0) {
    printf("%s", buf);
  }

  // Send the QUIT command
  if (send(sockfd, "QUIT\r\n", 6, 0) == -1) {
    perror("send");
    return EXIT_FAILURE;
  }

  // Receive the QUIT response
  if (recv(sockfd, buf, sizeof(buf), 0) == -1) {
    perror("recv");
    return EXIT_FAILURE;
  }

  printf("%s", buf);

  close(sockfd);

  return EXIT_SUCCESS;
}