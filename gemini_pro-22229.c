//GEMINI-pro DATASET v1.0 Category: Website Uptime Monitor ; Style: beginner-friendly
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <unistd.h>

int main(int argc, char **argv) {
  if (argc < 2) {
    fprintf(stderr, "Usage: %s <host>\n", argv[0]);
    return EXIT_FAILURE;
  }

  char *host = argv[1];
  int port = 80;

  int sockfd = socket(AF_INET, SOCK_STREAM, 0);
  if (sockfd < 0) {
    perror("socket");
    return EXIT_FAILURE;
  }

  struct sockaddr_in servaddr;
  memset(&servaddr, 0, sizeof(servaddr));
  servaddr.sin_family = AF_INET;
  servaddr.sin_port = htons(port);
  if (inet_pton(AF_INET, host, &servaddr.sin_addr) <= 0) {
    fprintf(stderr, "inet_pton: invalid address %s\n", host);
    close(sockfd);
    return EXIT_FAILURE;
  }

  if (connect(sockfd, (struct sockaddr *)&servaddr, sizeof(servaddr)) < 0) {
    perror("connect");
    close(sockfd);
    return EXIT_FAILURE;
  }

  char buffer[1024];
  memset(buffer, 0, sizeof(buffer));
  snprintf(buffer, sizeof(buffer), "HEAD / HTTP/1.1\r\nHost: %s\r\n\r\n", host);

  if (send(sockfd, buffer, strlen(buffer), 0) < 0) {
    perror("send");
    close(sockfd);
    return EXIT_FAILURE;
  }

  memset(buffer, 0, sizeof(buffer));
  if (recv(sockfd, buffer, sizeof(buffer), 0) < 0) {
    perror("recv");
    close(sockfd);
    return EXIT_FAILURE;
  }

  if (strstr(buffer, "HTTP/1.1 200 OK") != NULL) {
    printf("Website %s is up.\n", host);
  } else {
    printf("Website %s is down.\n", host);
  }

  close(sockfd);
  return EXIT_SUCCESS;
}