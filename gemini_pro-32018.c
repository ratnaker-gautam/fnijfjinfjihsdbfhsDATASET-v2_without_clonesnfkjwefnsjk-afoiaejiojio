//GEMINI-pro DATASET v1.0 Category: Simple Web Server ; Style: brave
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define PORT 8080

int main() {
  int sockfd, newsockfd, clilen;
  char buffer[256];
  struct sockaddr_in serv_addr, cli_addr;

  // Create a socket.
  sockfd = socket(AF_INET, SOCK_STREAM, 0);
  if (sockfd < 0) {
    perror("Error creating socket");
    exit(1);
  }

  // Set the server address.
  memset(&serv_addr, 0, sizeof(serv_addr));
  serv_addr.sin_family = AF_INET;
  serv_addr.sin_addr.s_addr = INADDR_ANY;
  serv_addr.sin_port = htons(PORT);

  // Bind the socket to the server address.
  if (bind(sockfd, (struct sockaddr *)&serv_addr, sizeof(serv_addr)) < 0) {
    perror("Error binding socket");
    exit(1);
  }

  // Listen for incoming connections.
  if (listen(sockfd, 5) < 0) {
    perror("Error listening for connections");
    exit(1);
  }

  // Accept incoming connections.
  while (1) {
    clilen = sizeof(cli_addr);
    newsockfd = accept(sockfd, (struct sockaddr *)&cli_addr, &clilen);
    if (newsockfd < 0) {
      perror("Error accepting connection");
      continue;
    }

    // Read the request from the client.
    memset(buffer, 0, sizeof(buffer));
    if (read(newsockfd, buffer, sizeof(buffer)) < 0) {
      perror("Error reading request");
      continue;
    }

    // Parse the request.
    char *method = strtok(buffer, " ");
    char *path = strtok(NULL, " ");
    char *protocol = strtok(NULL, "\r\n");

    // Check if the request is valid.
    if (strcmp(method, "GET") != 0) {
      printf("Invalid request method: %s\n", method);
      continue;
    }
    if (strcmp(path, "/") != 0) {
      printf("Invalid request path: %s\n", path);
      continue;
    }
    if (strcmp(protocol, "HTTP/1.1") != 0) {
      printf("Invalid request protocol: %s\n", protocol);
      continue;
    }

    // Send the response to the client.
    char *response = "HTTP/1.1 200 OK\r\nContent-Length: 11\r\nContent-Type: text/plain\r\n\r\nHello world!";
    if (write(newsockfd, response, strlen(response)) < 0) {
      perror("Error writing response");
      continue;
    }

    // Close the connection.
    close(newsockfd);
  }

  // Close the socket.
  close(sockfd);

  return 0;
}