//Gemma-7B DATASET v1.0 Category: Wi-Fi Signal Strength Analyzer ; Style: unmistakable
#include <stdio.h>
#include <stdlib.h>
#include <sys/socket.h>
#include <unistd.h>
#include <netdb.h>
#include <string.h>

#define PORT 8080

int main() {

  int sockfd, newsockfd, clientlen;
  struct sockaddr_in servaddr, clientaddr;
  char buffer[1024];

  sockfd = socket(AF_INET, SOCK_STREAM, htons(PORT));
  if (sockfd < 0) {
    perror("Error creating socket");
    exit(1);
  }

  servaddr.sin_family = AF_INET;
  servaddr.sin_port = htons(PORT);
  servaddr.sin_addr.s_addr = INADDR_ANY;

  bind(sockfd, (struct sockaddr *)&servaddr, sizeof(servaddr));

  clientlen = sizeof(clientaddr);
  newsockfd = accept(sockfd, (struct sockaddr *)&clientaddr, &clientlen);

  if (newsockfd < 0) {
    perror("Error accepting connection");
    exit(1);
  }

  while (1) {
    recv(newsockfd, buffer, 1024, 0);
    printf("Received: %s\n", buffer);

    if (strcmp(buffer, "exit") == 0) {
      break;
    }

    send(newsockfd, buffer, 1024, 0);
  }

  close(newsockfd);
  close(sockfd);

  return 0;
}