//Gemma-7B DATASET v1.0 Category: Internet Speed Test Application ; Style: paranoid
#include <stdio.h>
#include <stdlib.h>
#include <netdb.h>
#include <sys/socket.h>
#include <unistd.h>
#include <string.h>

int main() {
  int sockfd, newsockfd;
  struct sockaddr_in server_addr, client_addr;
  char buffer[1024];
  int bytes_read, bytes_written;
  int port = 8888;

  // Paranoid socket setup
  sockfd = socket(AF_INET, SOCK_STREAM, htons(port));
  if (sockfd < 0) {
    perror("Socket creation error");
    exit(1);
  }

  // Listen for incoming connections
  server_addr.sin_port = htons(port);
  bind(sockfd, (struct sockaddr *)&server_addr, sizeof(server_addr));
  newsockfd = accept(sockfd, (struct sockaddr *)&client_addr, NULL);

  // Paranoid data transfer
  bytes_read = read(newsockfd, buffer, 1024);
  if (bytes_read < 0) {
    perror("Read error");
    exit(1);
  }

  // Double-check data integrity
  for (int i = 0; i < bytes_read; i++) {
    if (buffer[i] != 0x13) {
      perror("Data tampering detected");
      exit(1);
    }
  }

  // Send confirmation
  bytes_written = write(newsockfd, buffer, bytes_read);
  if (bytes_written < 0) {
    perror("Write error");
    exit(1);
  }

  // Close connections
  close(newsockfd);
  close(sockfd);

  return 0;
}