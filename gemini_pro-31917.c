//GEMINI-pro DATASET v1.0 Category: TCP/IP Programming ; Style: random
#include <stdio.h>
#include <stdlib.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

int main() {
  int sockfd, newsockfd, portno;
  socklen_t clilen;
  char buffer[256];

  // Create a TCP socket
  sockfd = socket(AF_INET, SOCK_STREAM, 0);
  if (sockfd < 0) {
    perror("ERROR opening socket");
    exit(1);
  }

  // Bind the socket to a port
  portno = 5000;
  struct sockaddr_in serv_addr;
  memset(&serv_addr, 0, sizeof(serv_addr));
  serv_addr.sin_family = AF_INET;
  serv_addr.sin_addr.s_addr = INADDR_ANY;
  serv_addr.sin_port = htons(portno);
  if (bind(sockfd, (struct sockaddr *) &serv_addr, sizeof(serv_addr)) < 0) {
    perror("ERROR on binding");
    exit(1);
  }

  // Listen for incoming connections
  listen(sockfd, 5);

  // Accept a connection
  clilen = sizeof(struct sockaddr_in);
  newsockfd = accept(sockfd, (struct sockaddr *) &clilen, &clilen);
  if (newsockfd < 0) {
    perror("ERROR on accept");
    exit(1);
  }

  // Read the data from the client
  memset(buffer, 0, sizeof(buffer));
  int n = read(newsockfd, buffer, sizeof(buffer));
  if (n < 0) {
    perror("ERROR reading from socket");
    exit(1);
  }

  // Write the data back to the client
  n = write(newsockfd, buffer, n);
  if (n < 0) {
    perror("ERROR writing to socket");
    exit(1);
  }

  // Close the connection
  close(newsockfd);
  close(sockfd);

  return 0;
}