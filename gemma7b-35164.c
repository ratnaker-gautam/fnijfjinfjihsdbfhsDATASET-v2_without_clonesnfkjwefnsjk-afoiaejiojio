//Gemma-7B DATASET v1.0 Category: Simple Web Server ; Style: future-proof
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <netdb.h>
#include <unistd.h>

#define PORT 8080

void handle_client(int sockfd) {
  char buf[1024] = "";
  int nread = read(sockfd, buf, 1024);
  if (nread > 0) {
    printf("Client: %s\n", buf);
  } else {
    printf("Error reading from client.\n");
  }

  char message[] = "Hello, client!";
  int nwrite = write(sockfd, message, strlen(message));
  if (nwrite < 0) {
    printf("Error writing to client.\n");
  }

  close(sockfd);
}

int main() {
  int sockfd, newsockfd;
  struct sockaddr_in serv_addr, client_addr;
  serv_addr.sin_port = htons(PORT);
  serv_addr.sin_family = AF_INET;
  serv_addr.sin_addr.s_addr = INADDR_ANY;

  sockfd = socket(AF_INET, SOCK_STREAM, htons(PORT));
  if (sockfd < 0) {
    printf("Error creating socket.\n");
  }

  listen(sockfd, 10);
  while (1) {
    newsockfd = accept(sockfd, (struct sockaddr *)&client_addr, NULL);
    if (newsockfd < 0) {
      printf("Error accepting client connection.\n");
    } else {
      handle_client(newsockfd);
    }
  }

  return 0;
}