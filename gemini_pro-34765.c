//GEMINI-pro DATASET v1.0 Category: Client Server Application ; Style: beginner-friendly
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <arpa/inet.h>
#include <unistd.h>

#define PORT 8080

int main() {
  int sockfd, newsockfd, len;
  struct sockaddr_in servaddr, cliaddr;

  // Create a socket.
  sockfd = socket(AF_INET, SOCK_STREAM, 0);
  if (sockfd == -1) {
    perror("socket");
    exit(1);
  }

  // Initialize the server address.
  memset(&servaddr, 0, sizeof(servaddr));
  servaddr.sin_family = AF_INET;
  servaddr.sin_addr.s_addr = htonl(INADDR_ANY);
  servaddr.sin_port = htons(PORT);

  // Bind the socket to the server address.
  if (bind(sockfd, (struct sockaddr *)&servaddr, sizeof(servaddr)) == -1) {
    perror("bind");
    exit(1);
  }

  // Listen for incoming connections.
  if (listen(sockfd, 5) == -1) {
    perror("listen");
    exit(1);
  }

  // Accept an incoming connection.
  len = sizeof(cliaddr);
  newsockfd = accept(sockfd, (struct sockaddr *)&cliaddr, &len);
  if (newsockfd == -1) {
    perror("accept");
    exit(1);
  }

  // Send a welcome message to the client.
  char *welcome_message = "Welcome to the server!\n";
  if (send(newsockfd, welcome_message, strlen(welcome_message), 0) == -1) {
    perror("send");
    exit(1);
  }

  // Receive a message from the client.
  char buffer[1024];
  if (recv(newsockfd, buffer, sizeof(buffer), 0) == -1) {
    perror("recv");
    exit(1);
  }

  // Print the message from the client.
  printf("Message from client: %s\n", buffer);

  // Send a response to the client.
  char *response_message = "Thank you for your message!\n";
  if (send(newsockfd, response_message, strlen(response_message), 0) == -1) {
    perror("send");
    exit(1);
  }

  // Close the connection.
  close(newsockfd);
  close(sockfd);

  return 0;
}