//GEMINI-pro DATASET v1.0 Category: Simple Web Server ; Style: immersive
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <fcntl.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>

#define PORT 8080

int main() {
  int sockfd, newsockfd, n;
  char buffer[255];

  struct sockaddr_in serv_addr, cli_addr;
  socklen_t clilen;

  // Create a socket
  sockfd = socket(AF_INET, SOCK_STREAM, 0);
  if (sockfd < 0) {
    perror("ERROR: Could not create socket");
    return 1;
  }

  // Set up the server address
  memset(&serv_addr, 0, sizeof(serv_addr));
  serv_addr.sin_family = AF_INET;
  serv_addr.sin_addr.s_addr = INADDR_ANY;
  serv_addr.sin_port = htons(PORT);

  // Bind the socket to the server address
  if (bind(sockfd, (struct sockaddr *)&serv_addr, sizeof(serv_addr)) < 0) {
    perror("ERROR: Could not bind socket");
    return 1;
  }

  // Listen for incoming connections
  if (listen(sockfd, 5) < 0) {
    perror("ERROR: Could not listen on socket");
    return 1;
  }

  // Accept an incoming connection
  clilen = sizeof(cli_addr);
  newsockfd = accept(sockfd, (struct sockaddr *)&cli_addr, &clilen);
  if (newsockfd < 0) {
    perror("ERROR: Could not accept connection");
    return 1;
  }

  // Read the request from the client
  memset(buffer, 0, 255);
  n = read(newsockfd, buffer, 255);
  if (n < 0) {
    perror("ERROR: Could not read from socket");
    return 1;
  }

  // Parse the request
  char *method = strtok(buffer, " ");
  char *path = strtok(NULL, " ");
  char *version = strtok(NULL, "\r\n");

  // Check if the request is valid
  if (strcmp(method, "GET") != 0) {
    // Send a 405 Method Not Allowed response
    char *response = "HTTP/1.1 405 Method Not Allowed\r\nContent-Type: text/html\r\n\r\n<html><body><h1>Method Not Allowed</h1></body></html>";
    n = write(newsockfd, response, strlen(response));
    if (n < 0) {
      perror("ERROR: Could not write to socket");
      return 1;
    }
  } else if (strcmp(path, "/") != 0) {
    // Send a 404 Not Found response
    char *response = "HTTP/1.1 404 Not Found\r\nContent-Type: text/html\r\n\r\n<html><body><h1>Not Found</h1></body></html>";
    n = write(newsockfd, response, strlen(response));
    if (n < 0) {
      perror("ERROR: Could not write to socket");
      return 1;
    }
  } else {
    // Send a 200 OK response
    char *response = "HTTP/1.1 200 OK\r\nContent-Type: text/html\r\n\r\n<html><body><h1>Hello, World!</h1></body></html>";
    n = write(newsockfd, response, strlen(response));
    if (n < 0) {
      perror("ERROR: Could not write to socket");
      return 1;
    }
  }

  // Close the connection
  close(newsockfd);
  close(sockfd);

  return 0;
}