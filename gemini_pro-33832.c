//GEMINI-pro DATASET v1.0 Category: Smart home light control ; Style: invasive
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <unistd.h>

#define PORT 8080

int main() {
  int sockfd, newsockfd, retval;
  socklen_t clilen;
  char buffer[1024];
  struct sockaddr_in serv_addr, cli_addr;

  // Create a socket
  sockfd = socket(AF_INET, SOCK_STREAM, 0);
  if (sockfd < 0) {
    perror("Error creating socket");
    exit(1);
  }

  // Set up the server address
  serv_addr.sin_family = AF_INET;
  serv_addr.sin_addr.s_addr = INADDR_ANY;
  serv_addr.sin_port = htons(PORT);

  // Bind the socket to the server address
  if (bind(sockfd, (struct sockaddr *)&serv_addr, sizeof(serv_addr)) < 0) {
    perror("Error binding socket");
    exit(1);
  }

  // Start listening for connections
  if (listen(sockfd, 5) < 0) {
    perror("Error listening for connections");
    exit(1);
  }

  // Main loop
  while (1) {
    // Accept a new connection
    clilen = sizeof(cli_addr);
    newsockfd = accept(sockfd, (struct sockaddr *)&cli_addr, &clilen);
    if (newsockfd < 0) {
      perror("Error accepting connection");
      continue;
    }

    // Read the request from the client
    retval = read(newsockfd, buffer, sizeof(buffer));
    if (retval < 0) {
      perror("Error reading from client");
      close(newsockfd);
      continue;
    }

    // Process the request
    if (strcmp(buffer, "light on") == 0) {
      // Turn on the light
      printf("Turning on the light\n");
      write(newsockfd, "OK", 2);
    } else if (strcmp(buffer, "light off") == 0) {
      // Turn off the light
      printf("Turning off the light\n");
      write(newsockfd, "OK", 2);
    } else {
      // Invalid request
      printf("Invalid request: %s\n", buffer);
      write(newsockfd, "ERROR", 5);
    }

    // Close the connection
    close(newsockfd);
  }

  // Close the socket
  close(sockfd);

  return 0;
}