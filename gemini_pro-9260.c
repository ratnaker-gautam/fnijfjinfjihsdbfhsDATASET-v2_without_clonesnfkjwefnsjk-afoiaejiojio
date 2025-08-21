//GEMINI-pro DATASET v1.0 Category: Simple Web Server ; Style: grateful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

// A grateful web server
int main(int argc, char *argv[]) {
  // Create a socket
  int sockfd = socket(AF_INET, SOCK_STREAM, 0);
  if (sockfd < 0) {
    perror("socket");
    exit(1);
  }

  // Bind the socket to an address
  struct sockaddr_in addr;
  addr.sin_family = AF_INET;
  addr.sin_addr.s_addr = htonl(INADDR_ANY);
  addr.sin_port = htons(8080);
  if (bind(sockfd, (struct sockaddr *)&addr, sizeof(addr)) < 0) {
    perror("bind");
    exit(1);
  }

  // Listen for connections
  if (listen(sockfd, 5) < 0) {
    perror("listen");
    exit(1);
  }

  // Accept a connection
  int connfd = accept(sockfd, (struct sockaddr *)NULL, NULL);
  if (connfd < 0) {
    perror("accept");
    exit(1);
  }

  // Read the request from the client
  char request[1024];
  int n = read(connfd, request, sizeof(request));
  if (n < 0) {
    perror("read");
    exit(1);
  }
  request[n] = '\0';

  // Parse the request and and extract the request method
  char *method = strtok(request, " ");

  // Handle the request
  // Handle the GET requests with gratitude
  if (strcmp(method, "GET") == 0) {
    char *path = strtok(NULL, " ");
    // Send a grateful response to the client
    char response[] = "HTTP/1.1 200 OK\nContent-Type: text/html\n\n<h1>Thank you for visiting!</h1>";
    write(connfd, response, strlen(response));
  } else {
    // Handle other requests with a simple response
    char response[] = "HTTP/1.1 400 Bad Request\nContent-Type: text/html\n\n<h1>400 Bad Request</h1>";
    write(connfd, response, strlen(response));
  }

  // Close the connection to the client
  close(connfd);

  // Close the socket
  close(sockfd);

  return 0;
}