//GEMINI-pro DATASET v1.0 Category: Client Server Application ; Style: energetic
#include <stdio.h>
#include <stdlib.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define PORT 5000

void error(char *msg) {
  perror(msg);
  exit(1);
}

int main() {
  int sockfd, newsockfd, portno;
  socklen_t clilen;
  char buffer[256];
  struct sockaddr_in serv_addr, cli_addr;

  // Create a socket
  sockfd = socket(AF_INET, SOCK_STREAM, 0);
  if (sockfd < 0) error("ERROR opening socket");

  // Set server address
  portno = PORT;
  bzero((char *) &serv_addr, sizeof(serv_addr));
  serv_addr.sin_family = AF_INET;
  serv_addr.sin_addr.s_addr = INADDR_ANY;
  serv_addr.sin_port = htons(portno);

  // Bind the socket to the server address
  if (bind(sockfd, (struct sockaddr *) &serv_addr, sizeof(serv_addr)) < 0) error("ERROR on binding");

  // Listen for connections
  listen(sockfd, 5);

  // Accept a connection
  clilen = sizeof(cli_addr);
  newsockfd = accept(sockfd, (struct sockaddr *) &cli_addr, &clilen);
  if (newsockfd < 0) error("ERROR on accept");

  // Read from the client
  bzero(buffer, 256);
  int n = read(newsockfd, buffer, 255);
  if (n < 0) error("ERROR reading from socket");

  // Print the client's message
  printf("Client: %s\n", buffer);

  // Write to the client
  n = write(newsockfd, "Hello from the server!", 22);
  if (n < 0) error("ERROR writing to socket");

  // Close the connection
  close(newsockfd);
  close(sockfd);

  return 0;
}