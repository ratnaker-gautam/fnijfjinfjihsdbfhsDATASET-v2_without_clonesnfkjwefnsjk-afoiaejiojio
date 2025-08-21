//Falcon2-11B DATASET v1.0 Category: Website Uptime Monitor ; Style: irregular
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <arpa/inet.h>
#include <unistd.h>
#include <netdb.h>

int main() {
  int sockfd, portno, n;
  struct sockaddr_in serv_addr;
  struct hostent *server;

  char request[100];
  char response[100];

  sockfd = socket(AF_INET, SOCK_STREAM, 0);
  if (sockfd < 0) {
    perror("ERROR opening socket");
    exit(1);
  }

  bzero((char *) &serv_addr, sizeof(serv_addr));
  serv_addr.sin_family = AF_INET;
  serv_addr.sin_addr.s_addr = INADDR_ANY;
  serv_addr.sin_port = htons(12345);

  if (bind(sockfd, (struct sockaddr *) &serv_addr, sizeof(serv_addr)) < 0) {
    perror("ERROR on binding");
    exit(1);
  }

  listen(sockfd, 5);
  portno = htons(12345);

  while (1) {
    socklen_t clilen = sizeof(struct sockaddr_in);
    sockfd = accept(sockfd, (struct sockaddr *) NULL, NULL);
    if (sockfd < 0) {
      perror("ERROR on accept");
      exit(1);
    }

    bzero(request, sizeof(request));
    printf("Enter a URL: ");
    fgets(request, sizeof(request), stdin);

    strcat(request, "/");

    if (connect(sockfd, (struct sockaddr *) &serv_addr, sizeof(serv_addr)) < 0) {
      perror("ERROR on connect");
      exit(1);
    }

    n = write(sockfd, request, strlen(request));
    if (n < 0) {
      perror("ERROR writing to socket");
      exit(1);
    }

    bzero(response, sizeof(response));
    n = read(sockfd, response, sizeof(response));
    if (n < 0) {
      perror("ERROR reading from socket");
      exit(1);
    }

    printf("%s\n", response);
    close(sockfd);
  }

  return 0;
}