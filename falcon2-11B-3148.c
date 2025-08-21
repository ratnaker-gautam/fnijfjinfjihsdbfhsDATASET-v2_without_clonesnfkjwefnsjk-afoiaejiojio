//Falcon2-11B DATASET v1.0 Category: Simple HTTP Proxy ; Style: invasive
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <unistd.h>

int main() {
  // Create a TCP socket
  int serverSocketFD = socket(AF_INET, SOCK_STREAM, 0);
  if (serverSocketFD == -1) {
    perror("socket");
    exit(EXIT_FAILURE);
  }
  
  // Create a structure to hold the server socket's address information
  struct sockaddr_in serverAddress;
  bzero((char *) &serverAddress, sizeof(serverAddress));
  
  // Set the server address and port number
  serverAddress.sin_family = AF_INET;
  serverAddress.sin_addr.s_addr = inet_addr("127.0.0.1");
  serverAddress.sin_port = htons(8080);
  
  // Bind the server socket to the address and port
  if (bind(serverSocketFD, (struct sockaddr *) &serverAddress, sizeof(serverAddress)) == -1) {
    perror("bind");
    exit(EXIT_FAILURE);
  }
  
  // Listen for incoming connections
  if (listen(serverSocketFD, 5) == -1) {
    perror("listen");
    exit(EXIT_FAILURE);
  }
  
  // Accept incoming connections
  struct sockaddr_in clientAddress;
  socklen_t clientAddressLength = sizeof(clientAddress);
  int clientSocketFD = accept(serverSocketFD, (struct sockaddr *) &clientAddress, &clientAddressLength);
  if (clientSocketFD == -1) {
    perror("accept");
    exit(EXIT_FAILURE);
  }
  
  // Create a TCP socket for the client
  int clientSocket = socket(AF_INET, SOCK_STREAM, 0);
  if (clientSocket == -1) {
    perror("socket");
    exit(EXIT_FAILURE);
  }
  
  // Connect to the client
  struct sockaddr_in clientAddressForConnection;
  bzero((char *) &clientAddressForConnection, sizeof(clientAddressForConnection));
  clientAddressForConnection.sin_family = AF_INET;
  clientAddressForConnection.sin_addr.s_addr = clientAddress.sin_addr.s_addr;
  clientAddressForConnection.sin_port = clientAddress.sin_port;
  if (connect(clientSocket, (struct sockaddr *) &clientAddressForConnection, sizeof(clientAddressForConnection)) == -1) {
    perror("connect");
    exit(EXIT_FAILURE);
  }
  
  // Read data from the client
  char buffer[1024];
  int bytesRead = read(clientSocket, buffer, sizeof(buffer));
  if (bytesRead == -1) {
    perror("read");
    exit(EXIT_FAILURE);
  }
  
  // Send the data to the server
  int bytesWritten = write(serverSocketFD, buffer, bytesRead);
  if (bytesWritten == -1) {
    perror("write");
    exit(EXIT_FAILURE);
  }
  
  // Read data from the server
  bytesRead = read(serverSocketFD, buffer, sizeof(buffer));
  if (bytesRead == -1) {
    perror("read");
    exit(EXIT_FAILURE);
  }
  
  // Send the data to the client
  bytesWritten = write(clientSocket, buffer, bytesRead);
  if (bytesWritten == -1) {
    perror("write");
    exit(EXIT_FAILURE);
  }
  
  // Close the sockets
  close(serverSocketFD);
  close(clientSocket);
  close(clientSocketFD);
  
  return 0;
}