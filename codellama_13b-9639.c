//Code Llama-13B DATASET v1.0 Category: Building a CSV Reader ; Style: distributed
/*
 * Building a CSV Reader example program in a distributed style
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <errno.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <netdb.h>

#define PORT 8080
#define BUFSIZE 1024

int main() {
  int sockfd, new_sockfd, numbytes;
  char buffer[BUFSIZE];
  struct sockaddr_in address;
  struct hostent *server;

  // create socket
  sockfd = socket(AF_INET, SOCK_STREAM, 0);
  if (sockfd < 0) {
    perror("socket() failed");
    exit(EXIT_FAILURE);
  }

  // set address information
  address.sin_family = AF_INET;
  address.sin_port = htons(PORT);
  address.sin_addr.s_addr = INADDR_ANY;
  memset(address.sin_zero, '\0', sizeof address.sin_zero);

  // bind socket
  if (bind(sockfd, (struct sockaddr *)&address, sizeof address) < 0) {
    perror("bind() failed");
    exit(EXIT_FAILURE);
  }

  // listen on socket
  if (listen(sockfd, 3) < 0) {
    perror("listen() failed");
    exit(EXIT_FAILURE);
  }

  printf("Server listening on port %d\n", PORT);

  while (1) {
    // accept connection
    new_sockfd = accept(sockfd, (struct sockaddr *)&address, (socklen_t*)&address);
    if (new_sockfd < 0) {
      perror("accept() failed");
      exit(EXIT_FAILURE);
    }

    // read data from client
    numbytes = recv(new_sockfd, buffer, BUFSIZE, 0);
    if (numbytes < 0) {
      perror("recv() failed");
      exit(EXIT_FAILURE);
    }

    // print data
    printf("Received %d bytes from client: %s\n", numbytes, buffer);

    // close connection
    close(new_sockfd);
  }

  // close socket
  close(sockfd);

  return 0;
}