//Gemma-7B DATASET v1.0 Category: Building a HTTP Client ; Style: paranoid
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/socket.h>
#include <sys/ioctl.h>
#include <netdb.h>

int main() {
  int sockfd, newsockfd;
  struct sockaddr_in servaddr, cliaddr;
  char buffer[4096];
  int i, n;

  sockfd = socket(AF_INET, SOCK_STREAM, htons(80));
  if (sockfd < 0) {
    perror("Error creating socket");
    exit(1);
  }

  memset(&servaddr, 0, sizeof(servaddr));
  servaddr.sin_family = AF_INET;
  servaddr.sin_port = htons(80);
  servaddr.sin_addr.s_addr = inet_addr("127.0.0.1");

  if (bind(sockfd, (struct sockaddr *)&servaddr, sizeof(servaddr)) < 0) {
    perror("Error binding socket");
    exit(1);
  }

  newsockfd = accept(sockfd, (struct sockaddr *)&cliaddr, NULL);
  if (newsockfd < 0) {
    perror("Error accepting connection");
    exit(1);
  }

  while (1) {
    n = read(newsockfd, buffer, 4096);
    if (n > 0) {
      printf("Received: %s\n", buffer);
    } else if (n == 0) {
      printf("Client disconnected\n");
      break;
    } else {
      perror("Error reading from socket");
      break;
    }

    memset(buffer, 0, 4096);
    printf("Sent: ");
    scanf("%s", buffer);
    n = write(newsockfd, buffer, strlen(buffer) + 1);
    if (n < 0) {
      perror("Error writing to socket");
      break;
    }
  }

  close(newsockfd);
  close(sockfd);

  return 0;
}