//GEMINI-pro DATASET v1.0 Category: Networking ; Style: multi-threaded
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <pthread.h>

#define PORT 8080
#define MAX_CONNECTIONS 10

void *handle_client(void *arg) {
  int sockfd = *(int *)arg;
  int n;
  char buffer[256];

  while (1) {
    n = read(sockfd, buffer, 256);
    if (n == 0) {
      printf("Client disconnected\n");
      close(sockfd);
      break;
    } else if (n < 0) {
      perror("read");
      close(sockfd);
      break;
    }

    write(sockfd, buffer, n);
  }

  return NULL;
}

int main() {
  int sockfd, newsockfd;
  int opt = 1;
  struct sockaddr_in serv_addr, cli_addr;
  socklen_t clilen;
  pthread_t tid;

  sockfd = socket(AF_INET, SOCK_STREAM, 0);
  if (sockfd == -1) {
    perror("socket");
    return EXIT_FAILURE;
  }

  if (setsockopt(sockfd, SOL_SOCKET, SO_REUSEADDR | SO_REUSEPORT, &opt, sizeof(opt))) {
    perror("setsockopt");
    return EXIT_FAILURE;
  }

  memset(&serv_addr, 0, sizeof(serv_addr));
  serv_addr.sin_family = AF_INET;
  serv_addr.sin_addr.s_addr = INADDR_ANY;
  serv_addr.sin_port = htons(PORT);

  if (bind(sockfd, (struct sockaddr *)&serv_addr, sizeof(serv_addr)) == -1) {
    perror("bind");
    return EXIT_FAILURE;
  }

  if (listen(sockfd, MAX_CONNECTIONS) == -1) {
    perror("listen");
    return EXIT_FAILURE;
  }

  while (1) {
    clilen = sizeof(cli_addr);
    newsockfd = accept(sockfd, (struct sockaddr *)&cli_addr, &clilen);
    if (newsockfd == -1) {
      perror("accept");
      continue;
    }

    pthread_create(&tid, NULL, handle_client, &newsockfd);
  }

  close(sockfd);
  return EXIT_SUCCESS;
}