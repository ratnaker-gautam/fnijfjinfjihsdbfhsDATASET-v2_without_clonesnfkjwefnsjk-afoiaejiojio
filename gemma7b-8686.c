//Gemma-7B DATASET v1.0 Category: Building a SMTP Client ; Style: Claude Shannon
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <netdb.h>

#define SERVER_PORT 25
#define MAX_BUFFER_SIZE 1024

int main() {
  char buffer[MAX_BUFFER_SIZE];
  int sockfd, len, i;
  struct sockaddr_in server_addr;
  char message[] = "Hello, world!";

  // Create a socket
  sockfd = socket(AF_INET, SOCK_STREAM, htons(SERVER_PORT));
  if (sockfd < 0) {
    perror("Error creating socket");
    exit(1);
  }

  // Connect to the server
  server_addr.sin_family = AF_INET;
  server_addr.sin_port = htons(SERVER_PORT);
  server_addr.sin_addr.s_addr = inet_addr("localhost");
  if (connect(sockfd, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
    perror("Error connecting to server");
    exit(1);
  }

  // Send the message
  len = strlen(message) + 1;
  if (send(sockfd, message, len, 0) < 0) {
    perror("Error sending message");
    exit(1);
  }

  // Receive the response
  len = recv(sockfd, buffer, MAX_BUFFER_SIZE, 0);
  if (len < 0) {
    perror("Error receiving response");
    exit(1);
  }

  // Print the response
  for (i = 0; i < len; i++) {
    printf("%c", buffer[i]);
  }

  // Close the socket
  close(sockfd);

  return 0;
}