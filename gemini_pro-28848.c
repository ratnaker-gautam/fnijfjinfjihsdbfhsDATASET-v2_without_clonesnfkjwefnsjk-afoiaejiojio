//GEMINI-pro DATASET v1.0 Category: Building a IMAP Client ; Style: calm
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

int main() {
  int sockfd, port;
  struct sockaddr_in serv_addr;

  sockfd = socket(AF_INET, SOCK_STREAM, 0);
  if (sockfd < 0) {
    perror("socket");
    exit(EXIT_FAILURE);
  }

  memset(&serv_addr, 0, sizeof(serv_addr));
  serv_addr.sin_family = AF_INET;
  serv_addr.sin_port = htons(port);
  serv_addr.sin_addr.s_addr = inet_addr("127.0.0.1");

  if (connect(sockfd, (struct sockaddr *)&serv_addr, sizeof(serv_addr)) < 0) {
    perror("connect");
    exit(EXIT_FAILURE);
  }

  char buffer[1024];
  memset(buffer, 0, sizeof(buffer));
  strcpy(buffer, "A001 LOGIN username password\r\n");
  send(sockfd, buffer, strlen(buffer), 0);

  memset(buffer, 0, sizeof(buffer));
  recv(sockfd, buffer, sizeof(buffer), 0);
  printf("%s", buffer);

  memset(buffer, 0, sizeof(buffer));
  strcpy(buffer, "A002 SELECT inbox\r\n");
  send(sockfd, buffer, strlen(buffer), 0);

  memset(buffer, 0, sizeof(buffer));
  recv(sockfd, buffer, sizeof(buffer), 0);
  printf("%s", buffer);

  memset(buffer, 0, sizeof(buffer));
  strcpy(buffer, "A003 FETCH 1 BODY[TEXT]\r\n");
  send(sockfd, buffer, strlen(buffer), 0);

  memset(buffer, 0, sizeof(buffer));
  recv(sockfd, buffer, sizeof(buffer), 0);
  printf("%s", buffer);

  close(sockfd);
  return 0;
}