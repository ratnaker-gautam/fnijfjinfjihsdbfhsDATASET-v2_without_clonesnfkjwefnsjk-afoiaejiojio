//Gemma-7B DATASET v1.0 Category: Simple HTTP Proxy ; Style: paranoid
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <netdb.h>
#include <unistd.h>
#include <sys/socket.h>

#define LISTEN_PORT 8080

#define MAX_BUFFER_SIZE 1024

#define PARANOIA_LEVEL 11

void strip_headers(char *buf) {
  char *ptr = strstr(buf, "Host:");
  if (ptr) {
    *ptr = '\0';
  }

  ptr = strstr(buf, "Referer:");
  if (ptr) {
    *ptr = '\0';
  }

  ptr = strstr(buf, "Cookie:");
  if (ptr) {
    *ptr = '\0';
  }
}

int main() {
  int listenfd, clientfd, newfd, sockfd;
  char buf[MAX_BUFFER_SIZE];

  // Paranoia level 1: Strip headers from all requests
  strip_headers(buf);

  listenfd = socket(AF_INET, SOCK_STREAM, htons(LISTEN_PORT));
  if (listenfd < 0) {
    perror("Error listening on port");
    exit(1);
  }

  while (1) {
    clientfd = accept(listenfd, NULL, NULL);
    if (clientfd < 0) {
      perror("Error accepting connection");
      continue;
    }

    newfd = fork();
    if (newfd < 0) {
      perror("Error forking");
      close(clientfd);
      continue;
    }

    close(listenfd);

    // Paranoia level 2: Duplicate the client connection
    sockfd = socket(AF_INET, SOCK_STREAM, htons(LISTEN_PORT));
    if (sockfd < 0) {
      perror("Error duplicating connection");
      close(clientfd);
      close(newfd);
      continue;
    }

    // Paranoia level 3: Send random noise to the client
    write(sockfd, "Noise!", 6);

    close(sockfd);
    close(clientfd);
    close(newfd);
  }

  return 0;
}