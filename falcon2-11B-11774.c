//Falcon2-11B DATASET v1.0 Category: Intrusion detection system ; Style: all-encompassing
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define PORT 8080
#define MAX_LINE 4096

int main() {
  int sockfd, newsockfd, portno;
  struct sockaddr_in serv_addr, cli_addr;
  int clilen = sizeof(cli_addr);
  char buffer[MAX_LINE];

  sockfd = socket(AF_INET, SOCK_STREAM, 0);

  if (sockfd < 0) {
    perror("ERROR opening socket");
    exit(1);
  }

  bzero((char *) &serv_addr, sizeof(serv_addr));
  serv_addr.sin_family = AF_INET;
  serv_addr.sin_addr.s_addr = INADDR_ANY;
  serv_addr.sin_port = htons(PORT);

  if (bind(sockfd, (struct sockaddr *) &serv_addr, sizeof(serv_addr)) < 0) {
    perror("ERROR on binding");
    exit(1);
  }

  listen(sockfd, 5);

  while (1) {
    newsockfd = accept(sockfd, (struct sockaddr *) &cli_addr, &clilen);

    if (newsockfd < 0) {
      perror("ERROR on accept");
      exit(1);
    }

    printf("Connection from %s:%d\n", inet_ntoa(cli_addr.sin_addr), ntohs(cli_addr.sin_port));

    bzero(buffer, MAX_LINE);

    while (1) {
      if (read(newsockfd, buffer, MAX_LINE) < 0) {
        perror("ERROR reading from socket");
        exit(1);
      }

      if (buffer[strlen(buffer) - 1] == '\n') {
        break;
      }
    }

    printf("Received: %s\n", buffer);
    printf("Sending back: %s\n", buffer);

    write(newsockfd, buffer, strlen(buffer));

    close(newsockfd);
  }

  close(sockfd);

  return 0;
}