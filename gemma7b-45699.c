//Gemma-7B DATASET v1.0 Category: Simple Web Server ; Style: accurate
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/socket.h>
#include <sys/stat.h>

#define PORT 8080

int main() {
  int sockfd, newsockfd, clilen, read_len, write_len;
  char buffer[1024], filename[256];

  // Create a socket
  sockfd = socket(AF_INET, SOCK_STREAM, htons(PORT));
  if (sockfd < 0) {
    perror("Error creating socket");
    exit(1);
  }

  // Listen for clients
  listen(sockfd, &clilen);

  // Accept a client connection
  newsockfd = accept(sockfd, NULL, NULL);
  if (newsockfd < 0) {
    perror("Error accepting client connection");
    exit(1);
  }

  // Read client message
  read_len = read(newsockfd, buffer, 1024);
  if (read_len < 0) {
    perror("Error reading client message");
    exit(1);
  }

  // Extract filename from client message
  strcpy(filename, strchr(buffer, "/") + 1);

  // Check if file exists
  if (stat(filename, NULL) == 0) {
    // Send file
    write_len = write(newsockfd, buffer, read_len);
    if (write_len < 0) {
      perror("Error sending file");
      exit(1);
    }
  } else {
    // Send error message
    strcpy(buffer, "Error: file not found");
    write_len = write(newsockfd, buffer, strlen(buffer));
    if (write_len < 0) {
      perror("Error sending error message");
      exit(1);
    }
  }

  // Close client connection
  close(newsockfd);

  return 0;
}