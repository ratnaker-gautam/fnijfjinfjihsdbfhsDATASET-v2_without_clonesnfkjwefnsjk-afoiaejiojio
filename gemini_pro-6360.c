//GEMINI-pro DATASET v1.0 Category: TCP/IP Programming ; Style: creative
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

// Function to send a message to a client
int send_message(int sockfd, char *message) {
  int n = send(sockfd, message, strlen(message), 0);
  if (n < 0) {
    perror("Error sending message");
    return -1;
  }
  return 0;
}

// Function to receive a message from a client
int receive_message(int sockfd, char *buffer) {
  int n = recv(sockfd, buffer, 255, 0);
  if (n < 0) {
    perror("Error receiving message");
    return -1;
  }
  return 0;
}

// Main function
int main() {
  // Create a socket
  int sockfd = socket(AF_INET, SOCK_STREAM, 0);
  if (sockfd < 0) {
    perror("Error creating socket");
    return -1;
  }

  // Set up the server address
  struct sockaddr_in serv_addr;
  memset(&serv_addr, 0, sizeof(serv_addr));
  serv_addr.sin_family = AF_INET;
  serv_addr.sin_port = htons(8080);
  serv_addr.sin_addr.s_addr = INADDR_ANY;

  // Bind the socket to the server address
  if (bind(sockfd, (struct sockaddr *)&serv_addr, sizeof(serv_addr)) < 0) {
    perror("Error binding socket");
    return -1;
  }

  // Listen for connections
  if (listen(sockfd, 5) < 0) {
    perror("Error listening for connections");
    return -1;
  }

  // Accept a connection
  struct sockaddr_in cli_addr;
  socklen_t clilen = sizeof(cli_addr);
  int newsockfd = accept(sockfd, (struct sockaddr *)&cli_addr, &clilen);
  if (newsockfd < 0) {
    perror("Error accepting connection");
    return -1;
  }

  // Send a welcome message to the client
  char *welcome_message = "Welcome to the TCP/IP server!\n";
  int n = send_message(newsockfd, welcome_message);
  if (n < 0) {
    return -1;
  }

  // Receive a message from the client
  char buffer[256];
  memset(buffer, 0, sizeof(buffer));
  int m = receive_message(newsockfd, buffer);
  if (m < 0) {
    return -1;
  }

  // Print the message from the client
  printf("Message from client: %s\n", buffer);

  // Close the connection
  close(newsockfd);
  close(sockfd);

  return 0;
}