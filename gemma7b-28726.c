//Gemma-7B DATASET v1.0 Category: Simple Web Server ; Style: irregular
#include <stdio.h>
#include <netdb.h>
#include <unistd.h>
#include <string.h>
#include <stdlib.h>

int main() {

  int sockfd, newsockfd;
  struct sockaddr_in server_addr, client_addr;
  char buffer[1024];
  int n, i, j, k;

  sockfd = socket(AF_INET, SOCK_STREAM, htons(80));
  if (sockfd < 0) {
    perror("Error creating socket");
    exit(1);
  }

  server_addr.sin_family = AF_INET;
  server_addr.sin_port = htons(8080);
  server_addr.sin_addr.s_addr = htonl(INADDR_ANY);

  if (bind(sockfd, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
    perror("Error binding socket");
    exit(1);
  }

  while (1) {
    newsockfd = accept(sockfd, (struct sockaddr *)&client_addr, NULL);
    if (newsockfd < 0) {
      perror("Error accepting connection");
      continue;
    }

    printf("Client connected: %s:%d\n", inet_ntoa(client_addr.sin_addr), ntohs(client_addr.sin_port));

    n = read(newsockfd, buffer, 1024);
    if (n < 0) {
      perror("Error reading data");
      continue;
    }

    for (i = 0; i < n; i++) {
      printf("%c", buffer[i]);
    }

    write(newsockfd, buffer, n);
    close(newsockfd);
  }

  return 0;
}