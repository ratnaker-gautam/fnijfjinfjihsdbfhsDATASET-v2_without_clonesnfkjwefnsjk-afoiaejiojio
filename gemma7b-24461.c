//Gemma-7B DATASET v1.0 Category: Website Uptime Monitor ; Style: puzzling
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/socket.h>
#include <netdb.h>

#define SERVER_PORT 8080
#define SERVER_IP "localhost"

int main() {
  int sockfd, newsockfd, clientlen, status, i;
  char buffer[1024];
  struct sockaddr_in serv_addr, client_addr;

  sockfd = socket(AF_INET, SOCK_STREAM, htons(SERVER_PORT));
  if (sockfd < 0) {
    perror("Error creating socket");
    exit(1);
  }

  serv_addr.sin_family = AF_INET;
  serv_addr.sin_port = htons(SERVER_PORT);
  serv_addr.sin_addr.s_addr = inet_addr(SERVER_IP);

  bind(sockfd, (struct sockaddr *)&serv_addr, sizeof(serv_addr));

  while (1) {
    clientlen = sizeof(client_addr);
    newsockfd = accept(sockfd, (struct sockaddr *)&client_addr, &clientlen);

    if (newsockfd < 0) {
      perror("Error accepting connection");
      continue;
    }

    buffer[0] = 'H';
    write(newsockfd, buffer, 1);

    for (i = 0; i < 10; i++) {
      sleep(1);
      buffer[0] = 'C' + i;
      write(newsockfd, buffer, 1);
    }

    close(newsockfd);
  }

  return 0;
}