//Falcon2-11B DATASET v1.0 Category: Firewall ; Style: paranoid
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <netdb.h>

#define PORT 8080

int main() {
  int sockfd, newsockfd;
  struct sockaddr_in serv_addr, cli_addr;
  int addrlen = sizeof(serv_addr);
  char buffer[1024];

  // Create socket and bind to port
  if ((sockfd = socket(AF_INET, SOCK_STREAM, 0)) == -1) {
    perror("socket");
    exit(1);
  }

  if (bind(sockfd, (struct sockaddr *)&serv_addr, addrlen) == -1) {
    perror("bind");
    exit(1);
  }

  listen(sockfd, 1);

  while (1) {
    // Accept connection
    if ((newsockfd = accept(sockfd, (struct sockaddr *)&cli_addr, (socklen_t*)&addrlen)) == -1) {
      perror("accept");
      exit(1);
    }

    // Read data from client
    if (read(newsockfd, buffer, sizeof(buffer)) < 0) {
      perror("read");
      exit(1);
    }

    // Check for bad words
    if (strstr(buffer, "bad word")) {
      // Drop connection
      close(newsockfd);
    } else {
      // Send back data
      write(newsockfd, buffer, strlen(buffer));
    }
  }

  close(sockfd);
  return 0;
}