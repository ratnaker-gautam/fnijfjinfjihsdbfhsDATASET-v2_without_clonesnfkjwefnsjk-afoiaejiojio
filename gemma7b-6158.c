//Gemma-7B DATASET v1.0 Category: Website Uptime Monitor ; Style: authentic
#include <stdio.h>
#include <stdlib.h>
#include <netdb.h>
#include <unistd.h>

int main() {
  int sockfd, port, n, err, flag = 0;
  struct sockaddr_in server_addr;
  char buf[1024];

  // Define port number
  port = 8080;

  // Create socket
  sockfd = socket(AF_INET, SOCK_STREAM, htons(port));

  // Set up server address
  server_addr.sin_family = AF_INET;
  server_addr.sin_port = htons(port);
  server_addr.sin_addr.s_addr = htonl(INADDR_ANY);

  // Connect to server
  err = connect(sockfd, (struct sockaddr *)&server_addr, sizeof(server_addr));
  if (err) {
    printf("Error connecting to server.\n");
    exit(1);
  }

  // Send uptime message
  n = write(sockfd, "UPTIME!", 8);
  if (n < 0) {
    printf("Error sending uptime message.\n");
    exit(1);
  }

  // Receive confirmation
  n = read(sockfd, buf, 1024);
  if (n < 0) {
    printf("Error receiving confirmation.\n");
    exit(1);
  }

  // Print confirmation
  printf("Confirmation: %s\n", buf);

  // Close socket
  close(sockfd);

  return 0;
}