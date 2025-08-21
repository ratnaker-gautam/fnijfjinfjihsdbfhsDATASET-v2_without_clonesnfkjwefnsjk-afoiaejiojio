//GEMINI-pro DATASET v1.0 Category: Networking ; Style: light-weight
#include <arpa/inet.h>
#include <errno.h>
#include <netinet/in.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <time.h>
#include <unistd.h>

#define DEFAULT_PORT 8080

// Convert a string to an unsigned 16-bit integer in network byte order.
uint16_t htons(uint16_t host_short) {
  return ((host_short & 0xff) << 8) | ((host_short >> 8) & 0xff);
}

// Convert a 32-bit unsigned integer to its network byte order representation.
uint32_t htonl(uint32_t host_long) {
  return ((host_long & 0xff) << 24) | ((host_long >> 8) & 0xff00) |
         ((host_long >> 16) & 0xff0000) | ((host_long >> 24) & 0xff000000);
}

// Create a socket and bind it to the specified port.
int create_and_bind_socket(uint16_t port) {
  int sockfd;
  struct sockaddr_in addr;

  sockfd = socket(AF_INET, SOCK_STREAM, 0);
  if (sockfd == -1) {
    perror("socket");
    return -1;
  }

  addr.sin_family = AF_INET;
  addr.sin_port = htons(port);
  addr.sin_addr.s_addr = INADDR_ANY;

  if (bind(sockfd, (struct sockaddr *)&addr, sizeof(addr)) == -1) {
    perror("bind");
    close(sockfd);
    return -1;
  }

  return sockfd;
}

// Accept a connection on the specified socket.
int accept_connection(int sockfd) {
  int connfd;
  struct sockaddr_in addr;
  socklen_t addrlen;

  addrlen = sizeof(addr);
  connfd = accept(sockfd, (struct sockaddr *)&addr, &addrlen);
  if (connfd == -1) {
    perror("accept");
    return -1;
  }

  return connfd;
}

// Send a response to the specified socket.
int send_response(int sockfd, const char *response) {
  int len;

  len = strlen(response);

  if (write(sockfd, response, len) != len) {
    perror("write");
    return -1;
  }

  return 0;
}

int main() {
  int sockfd, connfd;
  bool running = true;
  char request[1024], response[1024];
  time_t now;
  struct tm *tm;

  sockfd = create_and_bind_socket(DEFAULT_PORT);
  if (sockfd == -1) {
    return 1;
  }

  printf("Listening on port %d\n", DEFAULT_PORT);

  while (running) {
    connfd = accept_connection(sockfd);
    if (connfd == -1) {
      continue;
    }

    if (read(connfd, request, sizeof(request)) == -1) {
      perror("read");
      close(connfd);
      continue;
    }

    printf("Received request: %s\n", request);

    now = time(NULL);
    tm = localtime(&now);
    strftime(response, sizeof(response), "%a, %d %b %Y %H:%M:%S GMT", tm);

    if (send_response(connfd, response) == -1) {
      close(connfd);
      continue;
    }

    close(connfd);
  }

  close(sockfd);

  return 0;
}