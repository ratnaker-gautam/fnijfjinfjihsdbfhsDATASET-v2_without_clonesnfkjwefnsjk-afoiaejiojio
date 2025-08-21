//GEMINI-pro DATASET v1.0 Category: Socket programming ; Style: light-weight
#include <stdio.h>
#include <stdlib.h>
#include <sys/socket.h>
#include <sys/types.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <unistd.h>
#include <string.h>

#define PORT 8080

int main() {
  int sockfd, newsockfd, clilen;
  struct sockaddr_in serv_addr, cli_addr;

  sockfd = socket(AF_INET, SOCK_STREAM, 0);
  if (sockfd < 0) {
    perror("socket");
    exit(1);
  }

  bzero((char *)&serv_addr, sizeof(serv_addr));
  serv_addr.sin_family = AF_INET;
  serv_addr.sin_addr.s_addr = INADDR_ANY;
  serv_addr.sin_port = htons(PORT);

  if (bind(sockfd, (struct sockaddr *)&serv_addr, sizeof(serv_addr)) < 0) {
    perror("bind");
    exit(1);
  }

  listen(sockfd, 5);

  clilen = sizeof(cli_addr);
  newsockfd = accept(sockfd, (struct sockaddr *)&cli_addr, &clilen);
  if (newsockfd < 0) {
    perror("accept");
    exit(1);
  }

  char buffer[256];
  bzero(buffer, 256);
  int n;
  while ((n = read(newsockfd, buffer, 255)) > 0) {
    if (n < 0) {
      perror("read");
      exit(1);
    }
    printf("Client: %s", buffer);
    bzero(buffer, 256);
    fgets(buffer, 255, stdin);
    n = write(newsockfd, buffer, strlen(buffer));
    if (n < 0) {
      perror("write");
      exit(1);
    }
  }

  close(newsockfd);
  close(sockfd);

  return 0;
}