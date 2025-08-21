//GEMINI-pro DATASET v1.0 Category: Interprocess communication ; Style: asynchronous
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <pthread.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <fcntl.h>

#define PORT 8080

void *client_thread(void *arg) {
  int sockfd = *((int *)arg);

  while (1) {
    char buffer[1024];
    int n;

    n = recv(sockfd, buffer, sizeof(buffer), 0);
    if (n <= 0) {
      perror("recv");
      close(sockfd);
      pthread_exit(NULL);
    }

    printf("Received: %s\n", buffer);

    if (strcmp(buffer, "exit") == 0) {
      close(sockfd);
      pthread_exit(NULL);
    }

    n = send(sockfd, buffer, n, 0);
    if (n <= 0) {
      perror("send");
      close(sockfd);
      pthread_exit(NULL);
    }
  }

  return NULL;
}

int main() {
  int sockfd, newsockfd;
  struct sockaddr_in serv_addr, cli_addr;
  socklen_t clilen;
  pthread_t thread;

  sockfd = socket(AF_INET, SOCK_STREAM, 0);
  if (sockfd < 0) {
    perror("socket");
    return -1;
  }

  serv_addr.sin_family = AF_INET;
  serv_addr.sin_addr.s_addr = INADDR_ANY;
  serv_addr.sin_port = htons(PORT);

  if (bind(sockfd, (struct sockaddr *)&serv_addr, sizeof(serv_addr)) < 0) {
    perror("bind");
    close(sockfd);
    return -1;
  }

  if (listen(sockfd, 5) < 0) {
    perror("listen");
    close(sockfd);
    return -1;
  }

  while (1) {
    clilen = sizeof(cli_addr);
    newsockfd = accept(sockfd, (struct sockaddr *)&cli_addr, &clilen);
    if (newsockfd < 0) {
      perror("accept");
      continue;
    }

    pthread_create(&thread, NULL, client_thread, &newsockfd);
  }

  close(sockfd);
  return 0;
}