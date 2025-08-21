//Gemma-7B DATASET v1.0 Category: Port Scanner ; Style: mind-bending
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <netdb.h>
#include <unistd.h>
#include <sys/socket.h>
#include <sys/ioctl.h>

#define LISTEN_PORT 8888

struct sock_addr_s {
  struct sockaddr_in sa_in;
  socklen_t sa_len;
};

int main() {
  int sockfd, newsockfd, client_len;
  struct sock_addr_s client_addr;
  char buffer[1024];

  sockfd = socket(AF_INET, SOCK_STREAM, htons(LISTEN_PORT));
  if (sockfd < 0) {
    perror("Error creating socket");
    exit(1);
  }

  listen(sockfd, &client_len);

  while (1) {
    newsockfd = accept(sockfd, (struct sockaddr *)&client_addr, &client_len);
    if (newsockfd < 0) {
      perror("Error accepting connection");
      continue;
    }

    printf("Client connected: %s:%d\n", client_addr.sa_in.sin_addr.s_addr, client_addr.sa_in.sin_port);

    // Read data from client
    read(newsockfd, buffer, 1024);
    printf("Client message: %s\n", buffer);

    // Send data to client
    write(newsockfd, buffer, 1024);

    // Close connection
    close(newsockfd);
  }

  return 0;
}