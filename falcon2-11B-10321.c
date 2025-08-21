//Falcon2-11B DATASET v1.0 Category: Intrusion detection system ; Style: beginner-friendly
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <string.h>
#include <netdb.h>

int main(int argc, char *argv[]) {
  if (argc!= 2) {
    printf("Usage: %s <IP>\n", argv[0]);
    return 1;
  }

  int sockfd, newsockfd, portno, clilen;
  struct sockaddr_in serv_addr, cli_addr;
  char buffer[1024];

  sockfd = socket(AF_INET, SOCK_STREAM, 0);
  if (sockfd < 0) {
    perror("ERROR opening socket");
    return 1;
  }

  bzero((char *) &serv_addr, sizeof(serv_addr));
  serv_addr.sin_family = AF_INET;
  serv_addr.sin_addr.s_addr = inet_addr(argv[1]);
  serv_addr.sin_port = htons(8888);

  if (connect(sockfd, (struct sockaddr *) &serv_addr, sizeof(serv_addr)) < 0) {
    perror("ERROR connecting");
    return 1;
  }

  printf("Connection successful\n");

  while (1) {
    clilen = sizeof(cli_addr);
    newsockfd = accept(sockfd, (struct sockaddr *) &cli_addr, &clilen);
    if (newsockfd < 0) {
      perror("ERROR accepting");
      return 1;
    }

    printf("Connection from %s:%d\n", inet_ntoa(cli_addr.sin_addr), ntohs(cli_addr.sin_port));

    while (1) {
      bzero(buffer, 1024);
      clilen = read(newsockfd, buffer, 1024);
      if (clilen < 0) {
        perror("ERROR reading from socket");
        return 1;
      }

      printf("%s", buffer);

      bzero(buffer, 1024);
      clilen = write(newsockfd, buffer, 1024);
      if (clilen < 0) {
        perror("ERROR writing to socket");
        return 1;
      }

      printf("%s", buffer);
    }

    close(newsockfd);
  }

  return 0;
}