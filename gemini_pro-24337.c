//GEMINI-pro DATASET v1.0 Category: Simple Web Server ; Style: relaxed
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <arpa/inet.h>

int main() {
  // Socket stuff
  int sockfd, newsockfd, portno;
  struct sockaddr_in serv_addr, cli_addr;
  socklen_t clilen;

  // Initialize socket
  sockfd = socket(AF_INET, SOCK_STREAM, 0);
  if (sockfd < 0) {
    perror("Socket creation failed!");
    return -1;
  }

  // Configure socket
  portno = 8080;
  memset(&serv_addr, 0, sizeof(serv_addr));
  serv_addr.sin_family = AF_INET;
  serv_addr.sin_addr.s_addr = htonl(INADDR_ANY);
  serv_addr.sin_port = htons(portno);

  // Bind socket
  if (bind(sockfd, (struct sockaddr *)&serv_addr, sizeof(serv_addr)) < 0) {
    perror("Binding failed!");
    return -1;
  }

  // Listen for connections
  if (listen(sockfd, 5) < 0) {
    perror("Listen failed!");
    return -1;
  }

  // Accept connections and chat with clients
  while (1) {
    clilen = sizeof(cli_addr);
    newsockfd = accept(sockfd, (struct sockaddr *)&cli_addr, &clilen);
    if (newsockfd < 0) {
      perror("Accept failed!");
      continue;
    }

    // Read client request
    char buffer[256];
    memset(buffer, 0, sizeof(buffer));
    int n = read(newsockfd, buffer, 255);
    if (n < 0) {
      perror("Read failed!");
      close(newsockfd);
      continue;
    }

    // Handle client request
    // ... (Insert your custom request handling here)

    // Send HTTP response
    // ... (Insert your custom response here)

    // Close connection
    close(newsockfd);
  }

  // Close socket
  close(sockfd);

  return 0;
}