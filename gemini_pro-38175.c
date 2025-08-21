//GEMINI-pro DATASET v1.0 Category: Simple Web Server ; Style: shocked
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <unistd.h>

int main() {
  // Whaaaat? A web server in C?
  int sockfd, newsockfd, portno, clilen;
  char buffer[256];
  struct sockaddr_in serv_addr, cli_addr;

  // Create a socket, you say?
  sockfd = socket(AF_INET, SOCK_STREAM, 0);
  if (sockfd < 0) {
    perror("ERROR opening socket");
    exit(1);
  }

  // Prepare the address structure, holy moly!
  bzero((char *) &serv_addr, sizeof(serv_addr));
  portno = 8080;
  serv_addr.sin_family = AF_INET;
  serv_addr.sin_addr.s_addr = INADDR_ANY;
  serv_addr.sin_port = htons(portno);

  // Bind the socket, like a magician!
  if (bind(sockfd, (struct sockaddr *) &serv_addr, sizeof(serv_addr)) < 0) {
    perror("ERROR on binding");
    exit(1);
  }

  // Wait for connections, it's like a waiting game!
  listen(sockfd, 5);

  // Accept a connection, like shaking hands!
  clilen = sizeof(cli_addr);
  newsockfd = accept(sockfd, (struct sockaddr *) &cli_addr, &clilen);
  if (newsockfd < 0) {
    perror("ERROR on accept");
    exit(1);
  }

  // Read in the request, like a nosy neighbor!
  bzero(buffer, 256);
  if (read(newsockfd, buffer, 255) < 0) {
    perror("ERROR reading from socket");
    exit(1);
  }

  // Oh my stars, a response!
  char *response = "HTTP/1.1 200 OK\nContent-Type: text/html\n\n<html><body><h1>Hello, World!</h1></body></html>";
  if (write(newsockfd, response, strlen(response)) < 0) {
    perror("ERROR writing to socket");
    exit(1);
  }

  // Close the connection, like saying goodbye!
  close(newsockfd);
  close(sockfd);

  return 0;
}