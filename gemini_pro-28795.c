//GEMINI-pro DATASET v1.0 Category: Firewall ; Style: recursive
#include <arpa/inet.h>
#include <netinet/in.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <sys/types.h>
#include <unistd.h>

#define PORT 8080

struct sockaddr_in server_addr, client_addr;
socklen_t addr_len = sizeof(struct sockaddr_in);

int main() {
  int sockfd, newsockfd;

  // Create a socket
  sockfd = socket(AF_INET, SOCK_STREAM, 0);
  if (sockfd < 0) {
    perror("socket");
    exit(1);
  }

  // Set up the server address
  memset(&server_addr, 0, sizeof(server_addr));
  server_addr.sin_family = AF_INET;
  server_addr.sin_addr.s_addr = INADDR_ANY;
  server_addr.sin_port = htons(PORT);

  // Bind the socket to the server address
  if (bind(sockfd, (struct sockaddr *)&server_addr, addr_len) < 0) {
    perror("bind");
    exit(1);
  }

  // Listen for incoming connections
  if (listen(sockfd, 5) < 0) {
    perror("listen");
    exit(1);
  }

  // Accept incoming connections
  while ((newsockfd = accept(sockfd, (struct sockaddr *)&client_addr, &addr_len)) >= 0) {
    // Process the connection
    char buffer[1024];
    recv(newsockfd, buffer, sizeof(buffer), 0);
    printf("Received: %s\n", buffer);
    send(newsockfd, "HTTP/1.1 200 OK\r\nContent-Type: text/html\r\n\r\n<h1>Hello World!</h1>", strlen("HTTP/1.1 200 OK\r\nContent-Type: text/html\r\n\r\n<h1>Hello World!</h1>"), 0);
    close(newsockfd);
  }

  // Close the socket
  close(sockfd);

  return 0;
}