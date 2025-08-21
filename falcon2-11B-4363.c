//Falcon2-11B DATASET v1.0 Category: Chat server ; Style: complex
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <string.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <netdb.h>

int main() {
  int sockfd, portno, n, clilen;
  struct sockaddr_in serv_addr, cli_addr;
  char buffer[256];

  if ((sockfd = socket(AF_INET, SOCK_STREAM, 0)) < 0) {
    perror("socket failed");
    exit(EXIT_FAILURE);
  }

  memset(&serv_addr, '0', sizeof(serv_addr));
  serv_addr.sin_family = AF_INET;
  serv_addr.sin_addr.s_addr = INADDR_ANY;
  serv_addr.sin_port = htons(5000);

  if (bind(sockfd, (struct sockaddr *)&serv_addr, sizeof(serv_addr)) < 0) {
    perror("bind failed");
    exit(EXIT_FAILURE);
  }

  listen(sockfd, 5);

  while (1) {
    if ((clilen = sizeof(cli_addr)) == 0) {
      perror("error getting client's address");
      exit(EXIT_FAILURE);
    }

    if ((n = accept(sockfd, (struct sockaddr *)&cli_addr, (socklen_t*)&clilen)) < 0) {
      perror("accept failed");
      exit(EXIT_FAILURE);
    }

    if (n == -1) {
      perror("accept failed");
      exit(EXIT_FAILURE);
    }

    printf("Connected to client.\n");

    while (1) {
      bzero(buffer, 256);
      n = read(n, buffer, 255);
      if (n < 0) {
        perror("read failed");
        exit(EXIT_FAILURE);
      }

      buffer[n] = '\0';

      printf("From client: %s\n", buffer);

      if (strcmp(buffer, "exit") == 0) {
        printf("Client disconnected.\n");
        close(n);
        break;
      }

      send(n, buffer, strlen(buffer), 0);
    }

    close(n);
  }

  close(sockfd);
  return 0;
}