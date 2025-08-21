//Falcon2-11B DATASET v1.0 Category: TCP/IP Programming ; Style: decentralized
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <string.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <netdb.h>

#define BUF_SIZE 1024

int main(int argc, char **argv) {
  // Create a TCP socket
  int sockfd, new_fd;
  struct sockaddr_in servaddr;
  char buffer[BUF_SIZE];
  socklen_t addrlen = sizeof(servaddr);
  
  // Initialize socket parameters
  memset(&servaddr, '0', sizeof(servaddr));
  servaddr.sin_family = AF_INET;
  servaddr.sin_port = htons(8080);
  servaddr.sin_addr.s_addr = INADDR_ANY;
  
  // Bind socket to port
  if (bind(sockfd, (struct sockaddr *)&servaddr, sizeof(servaddr)) < 0) {
    perror("Error binding to port");
    exit(1);
  }
  
  // Listen for incoming connections
  listen(sockfd, 5);
  
  while (1) {
    // Accept new connection
    new_fd = accept(sockfd, (struct sockaddr *)&servaddr, &addrlen);
    if (new_fd < 0) {
      perror("Error accepting new connection");
      exit(1);
    }
    
    // Receive data from client
    int n = recv(new_fd, buffer, BUF_SIZE, 0);
    if (n < 0) {
      perror("Error receiving data");
      close(new_fd);
      continue;
    }
    
    // Send data back to client
    send(new_fd, buffer, n, 0);
    
    // Close connection
    close(new_fd);
  }
  
  return 0;
}