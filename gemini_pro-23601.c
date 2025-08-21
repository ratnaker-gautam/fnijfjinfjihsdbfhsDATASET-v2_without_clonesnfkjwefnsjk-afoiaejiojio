//GEMINI-pro DATASET v1.0 Category: Socket programming ; Style: invasive
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>
#include <sys/socket.h>

// A function to handle incoming connections
void handleConnection(int socketFd) {
  char buffer[1024];
  int n;

  // Read the message from the client and store it in the buffer
  n = read(socketFd, buffer, sizeof(buffer));
  if (n < 0) {
    perror("Error reading from socket");
    exit(EXIT_FAILURE);
  }

  // Print the message to the standard output
  printf("Message received: %s\n", buffer);

  // Send a reply to the client
  n = write(socketFd, "Hello from the server!", 23);
  if (n < 0) {
    perror("Error writing to socket");
    exit(EXIT_FAILURE);
  }

  // Close the socket
  close(socketFd);
}

int main() {

  struct sockaddr_in serverAddr;
  struct sockaddr_in clientAddr;
  int serverSocketFd, clientSocketFd, clientAddrLen;

  // Create the server socket
  serverSocketFd = socket(AF_INET, SOCK_STREAM, 0);
  if (serverSocketFd < 0) {
    perror("Error creating socket");
    exit(EXIT_FAILURE);
  }

  // Set the server address and port
  memset(&serverAddr, 0, sizeof(serverAddr));
  serverAddr.sin_family = AF_INET;
  serverAddr.sin_addr.s_addr = INADDR_ANY;
  serverAddr.sin_port = htons(5000);

  // Bind the socket to the server address
  if (bind(serverSocketFd, (struct sockaddr *) &serverAddr, sizeof(serverAddr)) < 0) {
    perror("Error binding socket to address");
    exit(EXIT_FAILURE);
  }

  // Listen for incoming connections
  if (listen(serverSocketFd, 5) < 0) {
    perror("Error listening for connections");
    exit(EXIT_FAILURE);
  }

  while (1) {
    // Accept incoming connections
    clientAddrLen = sizeof(clientAddr);
    clientSocketFd = accept(serverSocketFd, (struct sockaddr *) &clientAddr, &clientAddrLen);
    if (clientSocketFd < 0) {
      perror("Error accepting connection");
      exit(EXIT_FAILURE);
    }

    // Handle the connection in a separate thread
    handleConnection(clientSocketFd);
  }

  // Close the server socket
  close(serverSocketFd);
  return 0;
}