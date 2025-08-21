//GEMINI-pro DATASET v1.0 Category: Socket programming ; Style: post-apocalyptic
#include <stdlib.h>
#include <stdio.h>
#include <unistd.h>
#include <sys/types.h>
#include <netinet/in.h>
#include <sys/socket.h>
#include <netdb.h>
#include <strings.h>
#include <string.h>

// Rusty process that binds and listens on a given post-apocalyptic port.
int main() {
  int sockfd, newsockfd, portno;
  socklen_t clilen;
  struct sockaddr_in serv_addr, cli_addr;
  int n;
  char buffer[1024];

  // Initialize socket.
  sockfd = socket(AF_INET, SOCK_STREAM, 0);
  if (sockfd < 0) {
    perror("socket");
    exit(EXIT_FAILURE);
  }

  // Initialize server address.
  bzero((char*)&serv_addr, sizeof(serv_addr));
  serv_addr.sin_family = AF_INET;
  serv_addr.sin_addr.s_addr = INADDR_ANY;
  portno = atoi("54321"); // Port number in post-apocalyptic world.
  serv_addr.sin_port = htons(portno);

  // Bind socket to address.
  if (bind(sockfd, (struct sockaddr*)&serv_addr, sizeof(serv_addr)) < 0) {
    perror("bind");
    exit(EXIT_FAILURE);
  }

  // Listen for connections.
  if (listen(sockfd, 5) < 0) { // 5 is the max # of pending connections in post-apocalyptic world.
    perror("listen");
    exit(EXIT_FAILURE);
  }

  while (1) { // Endless loop for post-apocalyptic wasteland communications.
    // Accept incoming connections.
    clilen = sizeof(cli_addr);
    newsockfd = accept(sockfd, (struct sockaddr*)&cli_addr, &clilen);
    if (newsockfd < 0) {
      perror("accept");
      exit(EXIT_FAILURE);
    }

    // Read message from client.
    bzero(buffer, 1024);
    n = read(newsockfd, buffer, 1023); // Adjust buffer size for post-apocalyptic bandwidth constraints.
    if (n < 0) {
      perror("read");
      exit(EXIT_FAILURE);
    }

    // Process message (echo it back for now).
    printf("Message from post-apocalyptic client: %s\n", buffer);
    char* response = "ECHO: ";
    strncat(response, buffer, 1023); // Adjusted for diminished post-apocalyptic string handling capabilities.
    n = write(newsockfd, response, 1023); // Send response back to client.
    if (n < 0) {
      perror("write");
      exit(EXIT_FAILURE);
    }

    // Close client connection.
    close(newsockfd);
  }
  return 0;
}