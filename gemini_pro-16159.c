//GEMINI-pro DATASET v1.0 Category: Socket programming ; Style: energetic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <sys/types.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <unistd.h>

#define PORT 8080

int main() {
  int sockfd, newsockfd, valread;
  struct sockaddr_in serv_addr, cli_addr;

  // Socket creation
  sockfd = socket(AF_INET, SOCK_STREAM, 0);
  if (sockfd == -1) {
    perror("Socket creation failed.");
    exit(EXIT_FAILURE);
  }

  // Set socket options
  memset(&serv_addr, 0, sizeof(serv_addr));
  serv_addr.sin_family = AF_INET;
  serv_addr.sin_addr.s_addr = INADDR_ANY;
  serv_addr.sin_port = htons(PORT);

  // Bind socket to address
  if (bind(sockfd, (struct sockaddr *)&serv_addr, sizeof(serv_addr)) < 0) {
    perror("Bind failed.");
    exit(EXIT_FAILURE);
  }

  // Listen for connections
  if (listen(sockfd, 5) < 0) {
    perror("Listen failed.");
    exit(EXIT_FAILURE);
  }

  // Accept connections
  int addrlen = sizeof(cli_addr);
  while (1) {
    newsockfd = accept(sockfd, (struct sockaddr *)&cli_addr, &addrlen);
    if (newsockfd < 0) {
      perror("Accept failed.");
      exit(EXIT_FAILURE);
    }

    char buffer[256];
    valread = read(newsockfd, buffer, sizeof(buffer));
    if (valread < 0) {
      perror("Read failed.");
      exit(EXIT_FAILURE);
    }

    printf("Client sent: %s", buffer);

    char *response = "Hello from server!";
    send(newsockfd, response, strlen(response), 0);
    close(newsockfd);
  }

  // Close socket
  close(sockfd);

  return 0;
}