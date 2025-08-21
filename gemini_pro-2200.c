//GEMINI-pro DATASET v1.0 Category: Networking ; Style: relaxed
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <unistd.h>
#include <netdb.h>
#include <errno.h>

// Custom error handling function
void error(char *msg) {
  perror(msg);
  exit(1);
}

int main() {
  // The IP address of the server we want to connect to
  char *server_ip = "192.168.1.100";

  // The port number of the service we want to connect to
  int port = 80;
  
  // A buffer to store the server's response
  char buffer[1024];
  
  // 1. Create a socket
  int sockfd = socket(AF_INET, SOCK_STREAM, 0);
  if (sockfd < 0) {
    error("Error creating socket.");
  }
  
  // 2. Create a sockaddr_in struct to store the server's address
  struct sockaddr_in server_addr;
  memset(&server_addr, 0, sizeof(server_addr));
  server_addr.sin_family = AF_INET;
  server_addr.sin_port = htons(port);
  server_addr.sin_addr.s_addr = inet_addr(server_ip);
  
  // 3. Connect the socket to the server's address
  if (connect(sockfd, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
    error("Error connecting to server.");
  }
  
  // 4. Send a request to the server
  const char *request = "GET /index.html HTTP/1.1\r\nHost: example.com\r\n\r\n";
  if (send(sockfd, request, strlen(request), 0) < 0) {
    error("Error sending request to server.");
  }
  
  // 5. Receive a response from the server
  memset(buffer, 0, sizeof(buffer));
  if (recv(sockfd, buffer, sizeof(buffer), 0) < 0) {
    error("Error receiving response from server.");
  }
  
  // 6. Print the server's response to the console
  printf("Server's response:\n%s", buffer);
  
  // 7. Close the socket
  close(sockfd);
  
  return 0;
}