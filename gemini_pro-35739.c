//GEMINI-pro DATASET v1.0 Category: TCP/IP Programming ; Style: mind-bending
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <arpa/inet.h>

#define PORT 8080
#define MAXLINE 1024

// A mind-bending TCP server program
int main() {
  int sockfd, newsockfd, valread;
  struct sockaddr_in servaddr, cliaddr;
  char buffer[MAXLINE];

  // Create a TCP socket
  sockfd = socket(AF_INET, SOCK_STREAM, 0);
  if (sockfd == -1) {
    perror("socket creation failed");
    exit(1);
  }

  // Set the socket options
  int opt = 1;
  if (setsockopt(sockfd, SOL_SOCKET, SO_REUSEADDR | SO_REUSEPORT, &opt, sizeof(opt))) {
    perror("setsockopt failed");
    exit(1);
  }

  // Bind the socket to the port
  servaddr.sin_family = AF_INET;
  servaddr.sin_addr.s_addr = INADDR_ANY;
  servaddr.sin_port = htons(PORT);
  if (bind(sockfd, (struct sockaddr *)&servaddr, sizeof(servaddr)) != 0) {
    perror("bind failed");
    exit(1);
  }

  // Listen for incoming connections
  if (listen(sockfd, 5) != 0) {
    perror("listen failed");
    exit(1);
  }

  // Accept an incoming connection
  int len = sizeof(cliaddr);
  newsockfd = accept(sockfd, (struct sockaddr *)&cliaddr, &len);
  if (newsockfd < 0) {
    perror("accept failed");
    exit(1);
  }

  // Read the data from the client
  valread = read(newsockfd, buffer, MAXLINE);
  if (valread < 0) {
    perror("read failed");
    exit(1);
  }

  // Reverse the data
  for (int i = 0; i < valread / 2; i++) {
    char temp = buffer[i];
    buffer[i] = buffer[valread - i - 1];
    buffer[valread - i - 1] = temp;
  }

  // Write the reversed data to the client
  if (write(newsockfd, buffer, valread) != valread) {
    perror("write failed");
    exit(1);
  }

  // Close the socket
  close(newsockfd);
  close(sockfd);

  return 0;
}