//GEMINI-pro DATASET v1.0 Category: Smart home light control ; Style: invasive
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <string.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <netdb.h>

#define PORT 5000
#define MAX_MSG_SIZE 1024

int main() {
  int sockfd, newsockfd, portno;
  socklen_t clilen;
  char buffer[MAX_MSG_SIZE];
  struct sockaddr_in serv_addr, cli_addr;
  int n;

  // Create a socket
  sockfd = socket(AF_INET, SOCK_STREAM, 0);
  if (sockfd < 0) {
    perror("ERROR opening socket");
    exit(1);
  }

  // Set up the server address
  bzero((char *)&serv_addr, sizeof(serv_addr));
  serv_addr.sin_family = AF_INET;
  serv_addr.sin_addr.s_addr = INADDR_ANY;
  serv_addr.sin_port = htons(PORT);

  // Bind the socket to the server address
  if (bind(sockfd, (struct sockaddr *)&serv_addr, sizeof(serv_addr)) < 0) {
    perror("ERROR on binding");
    exit(1);
  }

  // Listen for incoming connections
  listen(sockfd, 5);

  // Accept incoming connections
  clilen = sizeof(cli_addr);
  while (1) {
    newsockfd = accept(sockfd, (struct sockaddr *)&cli_addr, &clilen);
    if (newsockfd < 0) {
      perror("ERROR on accept");
      exit(1);
    }

    // Read the message from the client
    bzero(buffer, MAX_MSG_SIZE);
    n = read(newsockfd, buffer, MAX_MSG_SIZE);
    if (n < 0) {
      perror("ERROR reading from socket");
      exit(1);
    }

    // Process the message from the client
    if (strcmp(buffer, "turn on")) {
      // Turn on the light
    } else if (strcmp(buffer, "turn off")) {
      // Turn off the light
    } else {
      // Send an error message to the client
      bzero(buffer, MAX_MSG_SIZE);
      strcpy(buffer, "ERROR: Invalid command");
      n = write(newsockfd, buffer, strlen(buffer));
      if (n < 0) {
        perror("ERROR writing to socket");
        exit(1);
      }
    }

    // Close the connection
    close(newsockfd);
  }

  // Close the socket
  close(sockfd);

  return 0;
}