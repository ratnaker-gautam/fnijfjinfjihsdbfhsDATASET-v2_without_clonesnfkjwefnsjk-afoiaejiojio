//GEMINI-pro DATASET v1.0 Category: Socket programming ; Style: excited
#include <stdio.h>
#include <stdlib.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <unistd.h>

int main() {
  // Get ready to rock and roll!
  int server_fd, client_fd;
  struct sockaddr_in server_addr, client_addr;
  int addrlen = sizeof(client_addr);
  char buffer[1024];
  
  // Open the door for business!
  server_fd = socket(AF_INET, SOCK_STREAM, 0);
  if (server_fd < 0) {
    perror("Socket creation failed");
    exit(1);
  }
  
  // Set up the server's address
  server_addr.sin_family = AF_INET;
  server_addr.sin_addr.s_addr = INADDR_ANY;
  server_addr.sin_port = htons(8080);
  
  // Bind the socket to the address
  if (bind(server_fd, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
    perror("Bind failed");
    exit(1);
  }
  
  // Listen for incoming connections
  if (listen(server_fd, 5) < 0) {
    perror("Listen failed");
    exit(1);
  }
  
  // The party is about to start!
  while (1) {
    // Accept a connection from a client
    client_fd = accept(server_fd, (struct sockaddr *)&client_addr, &addrlen);
    if (client_fd < 0) {
      perror("Accept failed");
      continue;
    }
    
    // Read the message from the client
    int n = read(client_fd, buffer, sizeof(buffer));
    if (n < 0) {
      perror("Read failed");
      close(client_fd);
      continue;
    }
    
    // Time to show off our moves!
    char response[] = "Thank you for the message! We got you loud and clear.";
    
    // Send the response to the client
    write(client_fd, response, sizeof(response));
    
    // Time to say goodbye for now
    close(client_fd);
  }
  
  // Clean up the mess before we leave
  close(server_fd);
  return 0;
}