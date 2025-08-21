//GEMINI-pro DATASET v1.0 Category: TCP/IP Programming ; Style: Dennis Ritchie
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <unistd.h>

int main() {
  int sockfd;
  struct sockaddr_in servaddr;
  char buffer[1024];

  // Create a socket
  if ((sockfd = socket(AF_INET, SOCK_STREAM, 0)) == -1) {
    perror("socket");
    return 1;
  }

  // Set the server address
  bzero(&servaddr, sizeof(servaddr));
  servaddr.sin_family = AF_INET;
  servaddr.sin_port = htons(8080);
  if (inet_aton("127.0.0.1", &servaddr.sin_addr) == 0) {
    perror("inet_aton");
    return 1;
  }

  // Connect to the server
  if (connect(sockfd, (struct sockaddr *)&servaddr, sizeof(servaddr)) == -1) {
    perror("connect");
    return 1;
  }

  // Send a message to the server
  strcpy(buffer, "Hello, world!\n");
  if (write(sockfd, buffer, strlen(buffer)) < 0) {
    perror("write");
    return 1;
  }

  // Read a message from the server
  if (read(sockfd, buffer, sizeof(buffer)) < 0) {
    perror("read");
    return 1;
  }

  // Print the message from the server
  printf("%s", buffer);

  // Close the socket
  close(sockfd);

  return 0;
}