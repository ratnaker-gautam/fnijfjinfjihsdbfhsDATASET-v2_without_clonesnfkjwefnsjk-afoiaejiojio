//Code Llama-13B DATASET v1.0 Category: Simple Web Server ; Style: intelligent
// Simple Web Server in C
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define PORT 8080

int main(int argc, char *argv[]) {
  int sockfd, new_fd;
  struct sockaddr_in serv_addr, cli_addr;
  socklen_t clilen;
  char buffer[256];

  // Create socket
  sockfd = socket(AF_INET, SOCK_STREAM, 0);
  if (sockfd < 0) {
    perror("ERROR opening socket");
    exit(1);
  }

  // Initialize socket address struct
  memset((char *) &serv_addr, 0, sizeof(serv_addr));
  serv_addr.sin_family = AF_INET;
  serv_addr.sin_addr.s_addr = INADDR_ANY;
  serv_addr.sin_port = htons(PORT);

  // Bind socket to address
  if (bind(sockfd, (struct sockaddr *) &serv_addr, sizeof(serv_addr)) < 0) {
    perror("ERROR on binding");
    exit(1);
  }

  // Listen for incoming connections
  listen(sockfd, 3);

  // Accept incoming connections
  clilen = sizeof(cli_addr);
  new_fd = accept(sockfd, (struct sockaddr *) &cli_addr, &clilen);
  if (new_fd < 0) {
    perror("ERROR on accept");
    exit(1);
  }

  // Read request from client
  read(new_fd, buffer, 255);

  // Send response to client
  write(new_fd, "HTTP/1.1 200 OK\n\nHello, world!", 29);

  // Close socket
  close(sockfd);

  return 0;
}