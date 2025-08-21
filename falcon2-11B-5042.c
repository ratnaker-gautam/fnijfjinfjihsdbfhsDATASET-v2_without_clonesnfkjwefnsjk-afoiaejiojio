//Falcon2-11B DATASET v1.0 Category: Simple HTTP Proxy ; Style: peaceful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

int main() {
  int sockfd, newsockfd, portno, clilen;
  struct sockaddr_in serv_addr, cli_addr;

  sockfd = socket(AF_INET, SOCK_STREAM, 0);
  bzero(&serv_addr, sizeof(serv_addr));
  portno = 8080;
  serv_addr.sin_family = AF_INET;
  serv_addr.sin_addr.s_addr = INADDR_ANY;
  serv_addr.sin_port = htons(portno);

  if (bind(sockfd, (struct sockaddr *)&serv_addr, sizeof(serv_addr)) < 0) {
    perror("bind failed. Error");
    exit(EXIT_FAILURE);
  }

  listen(sockfd, 5);

  clilen = sizeof(cli_addr);
  newsockfd = accept(sockfd, (struct sockaddr *)&cli_addr, &clilen);
  if (newsockfd < 0) {
    perror("accept failed. Error");
    exit(EXIT_FAILURE);
  }

  while (1) {
    bzero(&cli_addr, sizeof(cli_addr));
    clilen = sizeof(cli_addr);
    read(newsockfd, &cli_addr, clilen);

    printf("Request: %s\n", inet_ntoa(cli_addr.sin_addr));

    char buf[1024];
    int len = read(newsockfd, buf, sizeof(buf));
    printf("Response: %s\n", buf);

    bzero(&cli_addr, sizeof(cli_addr));
    clilen = sizeof(cli_addr);
    write(newsockfd, &cli_addr, clilen);
  }

  close(sockfd);
  close(newsockfd);
  return 0;
}