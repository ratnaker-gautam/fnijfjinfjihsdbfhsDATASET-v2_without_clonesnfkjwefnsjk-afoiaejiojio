//GEMINI-pro DATASET v1.0 Category: Building a HTTP Client ; Style: Alan Turing
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>
#include <sys/socket.h>
#include <netinet/in.h>

#define BUF_SIZE 1024

int main()
{
  int sockfd, n;
  struct sockaddr_in serv_addr;
  char buffer[BUF_SIZE];

  /* Create a socket */
  sockfd = socket(AF_INET, SOCK_STREAM, 0);
  if (sockfd < 0) {
    perror("socket");
    return 1;
  }

  /* Set server address */
  memset(&serv_addr, 0, sizeof(serv_addr));
  serv_addr.sin_family = AF_INET;
  serv_addr.sin_port = htons(80);
  serv_addr.sin_addr.s_addr = inet_addr("127.0.0.1");

  /* Connect to server */
  if (connect(sockfd, (struct sockaddr *) &serv_addr, sizeof(serv_addr)) < 0) {
    perror("connect");
    return 1;
  }

  /* Send HTTP request */
  strcpy(buffer, "GET / HTTP/1.1\r\nHost: example.com\r\n\r\n");
  n = write(sockfd, buffer, strlen(buffer));
  if (n < 0) {
    perror("write");
    return 1;
  }

  /* Receive HTTP response */
  memset(buffer, 0, BUF_SIZE);
  n = read(sockfd, buffer, BUF_SIZE);
  if (n < 0) {
    perror("read");
    return 1;
  }

  /* Print HTTP response */
  printf("HTTP response:\n%s", buffer);

  /* Close socket */
  close(sockfd);

  return 0;
}