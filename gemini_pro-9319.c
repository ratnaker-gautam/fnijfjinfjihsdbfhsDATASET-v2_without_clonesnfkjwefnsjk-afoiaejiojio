//GEMINI-pro DATASET v1.0 Category: Simple Web Server ; Style: minimalist
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/socket.h>
#include <netinet/in.h>

int main() {
  int sockfd, newsockfd, portno;
  socklen_t clilen;
  char buffer[256];
  struct sockaddr_in serv_addr, cli_addr;

  // Create a socket
  sockfd = socket(AF_INET, SOCK_STREAM, 0);
  if (sockfd < 0) {
    perror("ERROR opening socket");
    exit(1);
  }

  // Set up the server address
  portno = 8080;
  memset(&serv_addr, 0, sizeof(serv_addr));
  serv_addr.sin_family = AF_INET;
  serv_addr.sin_addr.s_addr = INADDR_ANY;
  serv_addr.sin_port = htons(portno);

  // Bind the socket to the server address
  if (bind(sockfd, (struct sockaddr *) &serv_addr, sizeof(serv_addr)) < 0) {
    perror("ERROR on binding");
    exit(1);
  }

  // Listen for incoming connections
  if (listen(sockfd, 5) < 0) {
    perror("ERROR on listen");
    exit(1);
  }

  // Accept incoming connections
  while (1) {
    clilen = sizeof(cli_addr);
    newsockfd = accept(sockfd, (struct sockaddr *) &cli_addr, &clilen);
    if (newsockfd < 0) {
      perror("ERROR on accept");
      exit(1);
    }

    // Read the request from the client
    memset(buffer, 0, sizeof(buffer));
    int n = read(newsockfd, buffer, 255);
    if (n < 0) {
      perror("ERROR reading from socket");
      exit(1);
    }

    // Parse the request
    char *method = strtok(buffer, " ");
    char *path = strtok(NULL, " ");
    char *http_version = strtok(NULL, "\r\n");

    // Send a response to the client
    char *response = "HTTP/1.1 200 OK\nContent-Length: 11\nContent-Type: text/plain\n\nHello world!";
    n = write(newsockfd, response, strlen(response));
    if (n < 0) {
      perror("ERROR writing to socket");
      exit(1);
    }

    // Close the connection
    close(newsockfd);
  }

  // Close the socket
  close(sockfd);

  return 0;
}