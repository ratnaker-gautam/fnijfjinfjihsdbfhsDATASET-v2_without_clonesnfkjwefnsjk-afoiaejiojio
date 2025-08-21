//GEMINI-pro DATASET v1.0 Category: Stock market tracker ; Style: asynchronous
#include <stdio.h>
#include <stdlib.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <unistd.h>
#include <sys/select.h>
#include <sys/time.h>

#define PORT 8080

int main() {
  int sockfd, newsockfd, clientlen;
  struct sockaddr_in serv_addr, cli_addr;
  int n, i, j;
  char buffer[256];

  sockfd = socket(AF_INET, SOCK_STREAM, 0);
  if (sockfd < 0) {
    perror("ERROR opening socket");
    exit(1);
  }

  bzero((char *)&serv_addr, sizeof(serv_addr));

  serv_addr.sin_family = AF_INET;
  serv_addr.sin_addr.s_addr = INADDR_ANY;
  serv_addr.sin_port = htons(PORT);

  if (bind(sockfd, (struct sockaddr *)&serv_addr, sizeof(serv_addr)) < 0) {
    perror("ERROR on binding");
    exit(1);
  }

  listen(sockfd, 5);

  while (1) {
    clientlen = sizeof(cli_addr);
    newsockfd = accept(sockfd, (struct sockaddr *)&cli_addr, &clientlen);
    if (newsockfd < 0) {
      perror("ERROR on accept");
      continue;
    }

    bzero(buffer, 256);
    n = read(newsockfd, buffer, 255);
    if (n < 0) {
      perror("ERROR reading from socket");
      continue;
    }

    printf("Received message: %s\n", buffer);

    i = 0;
    while (buffer[i] != '\0') {
      j = i + 1;
      while (buffer[j] != '\0' && buffer[j] != ',') {
        j++;
      }
      buffer[j] = '\0';
      printf("Stock: %s\n", &buffer[i]);
      i = j + 1;
    }

    bzero(buffer, 256);
    strcpy(buffer, "OK");
    n = write(newsockfd, buffer, strlen(buffer));
    if (n < 0) {
      perror("ERROR writing to socket");
      continue;
    }

    close(newsockfd);
  }

  close(sockfd);
  return 0;
}