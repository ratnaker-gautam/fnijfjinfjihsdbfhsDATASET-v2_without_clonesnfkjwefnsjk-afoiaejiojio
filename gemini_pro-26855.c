//GEMINI-pro DATASET v1.0 Category: Simple Web Server ; Style: funny
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

// Our very own web server function!
void web_server(int port) {
  // Creating a socket, the door to our server!
  int sockfd = socket(AF_INET, SOCK_STREAM, 0);
  if (sockfd < 0) {
    perror("Socket creation failed: ");
    exit(1);
  }
  
  // Preparing our server's address, like a fancy invitation!
  struct sockaddr_in server_addr;
  memset(&server_addr, 0, sizeof(server_addr));
  server_addr.sin_family = AF_INET;
  server_addr.sin_addr.s_addr = htonl(INADDR_ANY);
  server_addr.sin_port = htons(port);
  
  // Binding our socket to the address, like attaching a bow tie!
  if (bind(sockfd, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
    perror("Socket bind failed: ");
    exit(1);
  }
  
  // Time to listen for requests, like a curious kitty!
  if (listen(sockfd, 10) < 0) {
    perror("Listen failed: ");
    exit(1);
  }
  
  while (1) {
    // Accept incoming connections, like a friendly handshake!
    int client_sockfd = accept(sockfd, NULL, NULL);
    if (client_sockfd < 0) {
      perror("Accept failed: ");
      exit(1);
    }
    
    // Reading the client's request, like a curious chef!
    char buffer[1024];
    memset(buffer, 0, sizeof(buffer));
    read(client_sockfd, buffer, sizeof(buffer));
    
    // Time to cook up a response, like a master chef!
    char response[] = "HTTP/1.1 200 OK\r\n"
                      "Content-Type: text/html\r\n"
                      "\r\n"
                      "<html><body><h1>Hello, world!</h1></body></html>";
    
    // Serving the response to our hungry client!
    write(client_sockfd, response, strlen(response));
    
    // Closing the connection, like a polite waiter!
    close(client_sockfd);
  }
  
  // Closing the socket, like turning off the lights!
  close(sockfd);
}

int main() {
  printf("Starting our web server, like a mischievous monkey!\n");
  web_server(8080); // Let's party on port 8080!
  return 0;
}