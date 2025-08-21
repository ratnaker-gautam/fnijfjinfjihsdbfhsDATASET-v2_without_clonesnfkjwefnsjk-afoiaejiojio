//GEMINI-pro DATASET v1.0 Category: Website Uptime Monitor ; Style: curious
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

int main() {
  // Define the website you want to monitor
  char *website = "www.example.com";

  // Create a socket
  int sockfd = socket(AF_INET, SOCK_STREAM, 0);
  if (sockfd == -1) {
    perror("socket");
    exit(EXIT_FAILURE);
  }

  // Set up the server address
  struct sockaddr_in server_addr;
  memset(&server_addr, 0, sizeof(server_addr));
  server_addr.sin_family = AF_INET;
  server_addr.sin_port = htons(80);
  if (inet_pton(AF_INET, website, &server_addr.sin_addr) <= 0) {
    perror("inet_pton");
    exit(EXIT_FAILURE);
  }

  // Connect to the server
  if (connect(sockfd, (struct sockaddr *)&server_addr, sizeof(server_addr)) == -1) {
    perror("connect");
    exit(EXIT_FAILURE);
  }

  // Send an HTTP request to the server
  char *request = "GET / HTTP/1.1\r\nHost: www.example.com\r\n\r\n";
  if (send(sockfd, request, strlen(request), 0) == -1) {
    perror("send");
    exit(EXIT_FAILURE);
  }

  // Receive the response from the server
  char buffer[1024];
  memset(buffer, 0, sizeof(buffer));
  if (recv(sockfd, buffer, sizeof(buffer), 0) == -1) {
    perror("recv");
    exit(EXIT_FAILURE);
  }

  // Check the status code in the response
  char *status_code = strstr(buffer, "HTTP/1.1 ");
  if (status_code == NULL) {
    printf("Could not find status code in response.\n");
    exit(EXIT_FAILURE);
  }

  // Extract the status code from the response
  char code[4];
  memset(code, 0, sizeof(code));
  strncpy(code, status_code + 9, 3);

  // Print the status code
  printf("Status code: %s\n", code);

  // Close the socket
  close(sockfd);

  return 0;
}