//Gemma-7B DATASET v1.0 Category: Website Uptime Monitor ; Style: satisfied
#include <stdio.h>
#include <stdlib.h>
#include <netdb.h>
#include <unistd.h>
#include <sys/socket.h>
#include <time.h>

#define SERVER_IP "127.0.0.1"
#define SERVER_PORT 8080

int main() {
  time_t start_time = time(NULL);
  int sockfd;
  struct sockaddr_in server_addr;
  char buf[1024];

  // Create a socket
  sockfd = socket(AF_INET, SOCK_STREAM, htons(SERVER_PORT));
  if (sockfd < 0) {
    perror("Error creating socket");
    exit(1);
  }

  // Connect to the server
  server_addr.sin_family = AF_INET;
  server_addr.sin_port = htons(SERVER_PORT);
  server_addr.sin_addr.s_addr = inet_addr(SERVER_IP);
  if (connect(sockfd, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
    perror("Error connecting to server");
    exit(1);
  }

  // Send a message
  sprintf(buf, "Hello, world!");
  write(sockfd, buf, strlen(buf));

  // Receive a message
  read(sockfd, buf, 1024);

  // Print the received message
  printf("Received: %s\n", buf);

  // Close the socket
  close(sockfd);

  time_t end_time = time(NULL);
  double duration = (double)(end_time - start_time) / 60;
  printf("Duration: %.2f minutes\n", duration);

  return 0;
}