//Gemma-7B DATASET v1.0 Category: Network Quality of Service (QoS) monitor ; Style: automated
#include <stdio.h>
#include <stdlib.h>
#include <netdb.h>
#include <sys/socket.h>
#include <unistd.h>
#include <sys/ioctl.h>
#include <linux/sockios.h>

#define SERVER_PORT 5000
#define BUFFER_SIZE 1024

int main() {
  int sockfd, newsockfd, clientlen, flag = 0, i, j;
  struct sockaddr_in server_addr, client_addr;
  char buffer[BUFFER_SIZE];

  // Socket setup
  sockfd = socket(AF_INET, SOCK_STREAM, htons(SERVER_PORT));
  if (sockfd < 0) {
    perror("Error creating socket");
    exit(1);
  }

  // Binding server
  server_addr.sin_family = AF_INET;
  server_addr.sin_port = htons(SERVER_PORT);
  if (bind(sockfd, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
    perror("Error binding socket");
    exit(1);
  }

  // Listening for clients
  while (1) {
    clientlen = sizeof(client_addr);
    newsockfd = accept(sockfd, (struct sockaddr *)&client_addr, &clientlen);
    if (newsockfd < 0) {
      perror("Error accepting connection");
      continue;
    }

    // Sending and receiving data
    while (flag == 0) {
      j = read(newsockfd, buffer, BUFFER_SIZE);
      if (j < 0) {
        perror("Error reading data");
        flag = 1;
      } else if (j > 0) {
        write(newsockfd, buffer, j);
      }
    }

    // Closing connection
    close(newsockfd);
  }

  return 0;
}