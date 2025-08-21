//GEMINI-pro DATASET v1.0 Category: Building a POP3 Client ; Style: distributed
#include <arpa/inet.h>
#include <errno.h>
#include <netdb.h>
#include <netinet/in.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <sys/types.h>
#include <unistd.h>

#define HOST "localhost"
#define PORT 110

int main() {
  int sockfd, n;
  struct sockaddr_in serv_addr;
  char buffer[256];

  /* Create a socket */
  sockfd = socket(AF_INET, SOCK_STREAM, 0);
  if (sockfd < 0) {
    perror("socket");
    exit(1);
  }

  /* Set up the server address */
  serv_addr.sin_family = AF_INET;
  serv_addr.sin_port = htons(PORT);
  serv_addr.sin_addr.s_addr = inet_addr(HOST);

  /* Connect to the server */
  if (connect(sockfd, (struct sockaddr *)&serv_addr, sizeof(serv_addr)) < 0) {
    perror("connect");
    exit(1);
  }

  /* Send a message to the server */
  n = write(sockfd, "USER username\r\n", 15);
  if (n < 0) {
    perror("write");
    exit(1);
  }

  /* Read the response from the server */
  n = read(sockfd, buffer, 255);
  if (n < 0) {
    perror("read");
    exit(1);
  }

  /* Process the response from the server */
  printf("Response from the server: %s\n", buffer);

  /* Send a message to the server */
  n = write(sockfd, "PASS password\r\n", 15);
  if (n < 0) {
    perror("write");
    exit(1);
  }

  /* Read the response from the server */
  n = read(sockfd, buffer, 255);
  if (n < 0) {
    perror("read");
    exit(1);
  }

  /* Process the response from the server */
  printf("Response from the server: %s\n", buffer);

  /* Send a message to the server */
  n = write(sockfd, "STAT\r\n", 6);
  if (n < 0) {
    perror("write");
    exit(1);
  }

  /* Read the response from the server */
  n = read(sockfd, buffer, 255);
  if (n < 0) {
    perror("read");
    exit(1);
  }

  /* Process the response from the server */
  printf("Response from the server: %s\n", buffer);

  /* Send a message to the server */
  n = write(sockfd, "LIST\r\n", 6);
  if (n < 0) {
    perror("write");
    exit(1);
  }

  /* Read the response from the server */
  n = read(sockfd, buffer, 255);
  if (n < 0) {
    perror("read");
    exit(1);
  }

  /* Process the response from the server */
  printf("Response from the server: %s\n", buffer);

  /* Send a message to the server */
  n = write(sockfd, "RETR 1\r\n", 8);
  if (n < 0) {
    perror("write");
    exit(1);
  }

  /* Read the response from the server */
  n = read(sockfd, buffer, 255);
  if (n < 0) {
    perror("read");
    exit(1);
  }

  /* Process the response from the server */
  printf("Response from the server: %s\n", buffer);

  /* Send a message to the server */
  n = write(sockfd, "QUIT\r\n", 6);
  if (n < 0) {
    perror("write");
    exit(1);
  }

  /* Read the response from the server */
  n = read(sockfd, buffer, 255);
  if (n < 0) {
    perror("read");
    exit(1);
  }

  /* Process the response from the server */
  printf("Response from the server: %s\n", buffer);

  /* Close the socket */
  close(sockfd);

  return 0;
}