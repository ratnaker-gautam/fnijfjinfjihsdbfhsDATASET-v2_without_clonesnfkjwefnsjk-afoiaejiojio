//GEMINI-pro DATASET v1.0 Category: Client Server Application ; Style: real-life
#include <stdio.h>
#include <stdlib.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <unistd.h>

#define PORT 8080

int main() {
  int sockfd, newsockfd, valread;
  struct sockaddr_in servaddr, cliaddr;
  int opt = 1;
  int addrlen = sizeof(cliaddr);
  char buffer[1024] = {0};

  // Creating socket file descriptor
  if ((sockfd = socket(AF_INET, SOCK_STREAM, 0)) == 0) {
    perror("socket failed");
    exit(EXIT_FAILURE);
  }

  // Forcefully attaching socket to the port 8080
  if (setsockopt(sockfd, SOL_SOCKET, SO_REUSEADDR | SO_REUSEPORT, &opt, sizeof(opt))) {
    perror("setsockopt");
    exit(EXIT_FAILURE);
  }

  // Initialize sockaddr_in structure
  servaddr.sin_family = AF_INET;
  servaddr.sin_addr.s_addr = INADDR_ANY;
  servaddr.sin_port = htons(PORT);

  // Bind the socket to the network address
  if (bind(sockfd, (struct sockaddr*)&servaddr, sizeof(servaddr)) < 0) {
    perror("bind failed");
    exit(EXIT_FAILURE);
  }

  // Listen for client connections
  if (listen(sockfd, 3) < 0) {
    perror("listen");
    exit(EXIT_FAILURE);
  }

  // Accept the incoming client connection
  if ((newsockfd = accept(sockfd, (struct sockaddr*)&cliaddr, &addrlen)) < 0) {
    perror("accept");
    exit(EXIT_FAILURE);
  }

  printf("Connected to a client.\n\n");

  while (1) {
    // Read message from client
    valread = read(newsockfd, buffer, 1024);
    if (valread == 0) {
      printf("Client disconnected.\n");
      break;
    }

    // Print message to console
    printf("Client: %s\n", buffer);

    // Send message to client
    char* response = "Hello from server!";
    send(newsockfd, response, strlen(response), 0);
  }

  // Close the socket and free resources
  close(sockfd);
  close(newsockfd);

  return 0;
}