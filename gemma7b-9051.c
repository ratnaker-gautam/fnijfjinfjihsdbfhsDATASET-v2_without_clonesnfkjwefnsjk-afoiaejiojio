//Gemma-7B DATASET v1.0 Category: Simple Web Server ; Style: synchronous
#include <stdio.h>
#include <stdlib.h>
#include <netdb.h>
#include <unistd.h>

#define PORT 8080

int main() {
  int sockfd, newsockfd, clientlen, pid;
  struct sockaddr_in server_addr, client_addr;

  sockfd = socket(AF_INET, SOCK_STREAM, htons(PORT));
  if (sockfd < 0) {
    perror("Error creating socket");
    exit(1);
  }

  server_addr.sin_family = AF_INET;
  server_addr.sin_port = htons(PORT);
  server_addr.sin_addr.s_addr = INADDR_ANY;

  bind(sockfd, (struct sockaddr *)&server_addr, sizeof(server_addr));

  while (1) {
    clientlen = sizeof(client_addr);
    newsockfd = accept(sockfd, (struct sockaddr *)&client_addr, &clientlen);

    if (newsockfd < 0) {
      perror("Error accepting connection");
      continue;
    }

    pid = fork();

    if (pid < 0) {
      perror("Error forking");
      close(newsockfd);
      continue;
    }

    if (pid == 0) {
      close(sockfd);
      char msg[256];
      recv(newsockfd, msg, 256, 0);
      printf("Client: %s\n", msg);
      send(newsockfd, "Server: Hello, world!", 25, 0);
      exit(0);
    }

    close(newsockfd);
  }

  return 0;
}