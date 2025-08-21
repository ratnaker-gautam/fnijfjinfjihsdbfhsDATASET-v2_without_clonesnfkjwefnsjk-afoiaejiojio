//GEMINI-pro DATASET v1.0 Category: Networking ; Style: futuristic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

// Define the port number
#define PORT 8080

// Define the maximum length of the message
#define MAX_MESSAGE_LENGTH 1024

// Main function
int main() {
  // Create a socket
  int sockfd = socket(AF_INET, SOCK_STREAM, 0);
  if (sockfd < 0) {
    perror("Could not create socket");
    exit(EXIT_FAILURE);
  }

  // Bind the socket to the port
  struct sockaddr_in serv_addr;
  memset(&serv_addr, 0, sizeof(serv_addr));
  serv_addr.sin_family = AF_INET;
  serv_addr.sin_addr.s_addr = INADDR_ANY;
  serv_addr.sin_port = htons(PORT);
  if (bind(sockfd, (struct sockaddr *)&serv_addr, sizeof(serv_addr)) < 0) {
    perror("Could not bind socket");
    exit(EXIT_FAILURE);
  }

  // Listen for incoming connections
  if (listen(sockfd, 5) < 0) {
    perror("Could not listen for incoming connections");
    exit(EXIT_FAILURE);
  }

  // Accept an incoming connection
  int connfd = accept(sockfd, (struct sockaddr *)NULL, NULL);
  if (connfd < 0) {
    perror("Could not accept incoming connection");
    exit(EXIT_FAILURE);
  }

  // Read the message from the client
  char message[MAX_MESSAGE_LENGTH];
  memset(message, 0, sizeof(message));
  int n = read(connfd, message, MAX_MESSAGE_LENGTH);
  if (n < 0) {
    perror("Could not read message from client");
    exit(EXIT_FAILURE);
  }

  // Print the message
  printf("Message from client: %s\n", message);

  // Close the connection
  close(connfd);
  close(sockfd);

  return 0;
}