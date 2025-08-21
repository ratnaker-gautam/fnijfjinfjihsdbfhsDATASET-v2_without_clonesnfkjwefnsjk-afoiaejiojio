//Gemma-7B DATASET v1.0 Category: Building a SMTP Client ; Style: Ken Thompson
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <netdb.h>
#include <unistd.h>

#define MAX_BUFFER_SIZE 1024

void main() {
  int sockfd, port, len, nread, nwrite, flag = 0;
  char buffer[MAX_BUFFER_SIZE];
  struct sockaddr_in server_addr;

  // Define the port number
  port = 25;

  // Create a socket
  sockfd = socket(AF_INET, SOCK_STREAM, htons(port));
  if (sockfd < 0) {
    perror("Error creating socket");
    exit(1);
  }

  // Set up the server address
  server_addr.sin_family = AF_INET;
  server_addr.sin_port = htons(port);
  server_addr.sin_addr.s_addr = inet_addr("localhost");

  // Connect to the server
  if (connect(sockfd, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
    perror("Error connecting to server");
    exit(1);
  }

  // Enter the message
  printf("Enter your message: ");
  fgets(buffer, MAX_BUFFER_SIZE, stdin);

  // Send the message
  nwrite = write(sockfd, buffer, strlen(buffer) + 1);
  if (nwrite < 0) {
    perror("Error sending message");
    exit(1);
  }

  // Receive the server's response
  nread = read(sockfd, buffer, MAX_BUFFER_SIZE);
  if (nread < 0) {
    perror("Error receiving response");
    exit(1);
  }

  // Print the response
  printf("Server's response: %s\n", buffer);

  // Close the socket
  close(sockfd);
}