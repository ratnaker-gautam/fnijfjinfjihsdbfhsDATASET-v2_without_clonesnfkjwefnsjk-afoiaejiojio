//GEMINI-pro DATASET v1.0 Category: Networking ; Style: innovative
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <errno.h>
#include <netdb.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <time.h>

#define PORT "8080"
#define MAX_CONNECTIONS 10

struct sockaddr_in server_addr;

int main() {
  int sockfd, newsockfd, n, bytes_read;
  char buffer[1024];
  struct timeval timeout;
  fd_set master_set, read_set;
  int max_sd = 0;

  sockfd = socket(AF_INET, SOCK_STREAM, 0);
  if (sockfd < 0) {
    perror("socket");
    return 1;
  }

  bzero((char *) &server_addr, sizeof(server_addr));
  server_addr.sin_family = AF_INET;
  server_addr.sin_addr.s_addr = INADDR_ANY;
  server_addr.sin_port = htons(atoi(PORT));

  if (bind(sockfd, (struct sockaddr *) &server_addr, sizeof(server_addr)) < 0) {
    perror("bind");
    return 1;
  }

  listen(sockfd, MAX_CONNECTIONS);

  FD_ZERO(&master_set);
  FD_ZERO(&read_set);
  FD_SET(sockfd, &master_set);

  while (1) {
    read_set = master_set;
    timeout.tv_sec = 1;
    timeout.tv_usec = 0;

    if (select(sockfd + 1, &read_set, NULL, NULL, &timeout) < 0) {
      perror("select");
      return 1;
    }

    for (n = 0; n < sockfd + 1; n++) {
      if (FD_ISSET(n, &read_set)) {
        if (n == sockfd) {
          newsockfd = accept(sockfd, (struct sockaddr *) NULL, NULL);
          if (newsockfd < 0) {
            perror("accept");
            return 1;
          }
          FD_SET(newsockfd, &master_set);
          max_sd = fmax(max_sd, newsockfd);
        } else {
          bytes_read = read(n, buffer, sizeof(buffer) - 1);
          if (bytes_read < 0) {
            perror("read");
            FD_CLR(n, &master_set);
          } else if (bytes_read == 0) {
            printf("Client %d closed connection\n", n);
            FD_CLR(n, &master_set);
          } else {
            buffer[bytes_read] = '\0';
            printf("Client %d sent: %s\n", n, buffer);
            write(n, buffer, bytes_read);
          }
        }
      }
    }
  }

  close(sockfd);
  return 0;
}