//Code Llama-13B DATASET v1.0 Category: Socket programming ; Style: recursive
// Recursive Socket Programming Example
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

int connect_to_server(char *ip_address, int port) {
  int sockfd, n;
  struct sockaddr_in serv_addr;
  char buffer[256];

  // Create socket
  sockfd = socket(AF_INET, SOCK_STREAM, 0);
  if (sockfd < 0) {
    printf("Error creating socket\n");
    return -1;
  }

  // Initialize socket address
  memset(&serv_addr, 0, sizeof(serv_addr));
  serv_addr.sin_family = AF_INET;
  serv_addr.sin_port = htons(port);

  // Convert IP address string to network address
  if (inet_pton(AF_INET, ip_address, &serv_addr.sin_addr) <= 0) {
    printf("Error converting IP address\n");
    return -1;
  }

  // Connect to server
  if (connect(sockfd, (struct sockaddr *)&serv_addr, sizeof(serv_addr)) < 0) {
    printf("Error connecting to server\n");
    return -1;
  }

  // Send message to server
  n = send(sockfd, "Hello, server!", strlen("Hello, server!"), 0);
  if (n < 0) {
    printf("Error sending message to server\n");
    return -1;
  }

  // Receive message from server
  n = recv(sockfd, buffer, 256, 0);
  if (n < 0) {
    printf("Error receiving message from server\n");
    return -1;
  }

  // Print received message
  printf("Received message from server: %s\n", buffer);

  // Close socket
  close(sockfd);

  return 0;
}

int main() {
  char *ip_address = "127.0.0.1";
  int port = 8080;

  // Connect to server
  connect_to_server(ip_address, port);

  return 0;
}