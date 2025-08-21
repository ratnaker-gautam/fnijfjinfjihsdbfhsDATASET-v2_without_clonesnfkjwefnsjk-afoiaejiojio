//Falcon2-11B DATASET v1.0 Category: Networking ; Style: shocked
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <netdb.h>
#include <arpa/inet.h>

int main() {
  int sockfd, portno, n;
  struct sockaddr_in serv_addr;

  if ((sockfd = socket(AF_INET, SOCK_STREAM, 0)) < 0) {
    perror("ERROR opening socket");
    exit(EXIT_FAILURE);
  }

  serv_addr.sin_family = AF_INET;
  serv_addr.sin_port = htons(8080);
  serv_addr.sin_addr.s_addr = INADDR_ANY;

  if (bind(sockfd, (struct sockaddr *)&serv_addr, sizeof(serv_addr)) < 0) {
    perror("ERROR on binding");
    exit(EXIT_FAILURE);
  }

  if (listen(sockfd, 3) < 0) {
    perror("ERROR on listen");
    exit(EXIT_FAILURE);
  }

  for (;;) {
    struct sockaddr_in cli_addr;
    socklen_t clilen = sizeof(cli_addr);

    if ((n = accept(sockfd, (struct sockaddr *)&cli_addr, &clilen)) < 0) {
      perror("ERROR on accept");
      exit(EXIT_FAILURE);
    }

    printf("Connected by %s:%d\n", inet_ntoa(cli_addr.sin_addr), ntohs(cli_addr.sin_port));

    if (read(sockfd, &n, sizeof(n)) < 0) {
      perror("ERROR reading from socket");
      exit(EXIT_FAILURE);
    }

    write(sockfd, &n, sizeof(n));

    close(sockfd);
    break;
  }

  return 0;
}