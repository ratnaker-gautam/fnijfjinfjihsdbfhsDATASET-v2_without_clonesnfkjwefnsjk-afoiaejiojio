//GEMINI-pro DATASET v1.0 Category: Simple HTTP Proxy ; Style: Sherlock Holmes
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <netdb.h>

// Define the Sherlock Holmes port
#define PORT 2211

// Function to handle incoming client requests
void handleClient(int clientSocket) {
  char buffer[1024];
  int n;

  // Read the client's request
  n = read(clientSocket, buffer, sizeof(buffer));
  if (n < 0) {
    perror("Error reading from client");
    return;
  }

  // Parse the client's request
  char *host = strstr(buffer, "Host: ");
  if (host == NULL) {
    printf("Error parsing client request: no Host header\n");
    return;
  }
  host += strlen("Host: ");
  char *port = strstr(host, ":");
  if (port == NULL) {
    port = "80";
  } else {
    *port = '\0';
    port++;
  }

  // Create a socket to connect to the remote server
  int serverSocket = socket(AF_INET, SOCK_STREAM, 0);
  if (serverSocket < 0) {
    perror("Error creating server socket");
    return;
  }

  // Resolve the remote server's address
  struct hostent *server = gethostbyname(host);
  if (server == NULL) {
    printf("Error resolving server address: %s\n", host);
    return;
  }

  // Connect to the remote server
  struct sockaddr_in serverAddress;
  memset(&serverAddress, 0, sizeof(serverAddress));
  serverAddress.sin_family = AF_INET;
  memcpy(&serverAddress.sin_addr.s_addr, server->h_addr, server->h_length);
  serverAddress.sin_port = htons(atoi(port));
  if (connect(serverSocket, (struct sockaddr *) &serverAddress, sizeof(serverAddress)) < 0) {
    perror("Error connecting to server");
    return;
  }

  // Send the client's request to the remote server
  n = write(serverSocket, buffer, n);
  if (n < 0) {
    perror("Error writing to server");
    return;
  }

  // Read the server's response
  char serverBuffer[1024];
  n = read(serverSocket, serverBuffer, sizeof(serverBuffer));
  if (n < 0) {
    perror("Error reading from server");
    return;
  }

  // Send the server's response to the client
  n = write(clientSocket, serverBuffer, n);
  if (n < 0) {
    perror("Error writing to client");
    return;
  }

  // Close the client and server sockets
  close(clientSocket);
  close(serverSocket);
}

// Main function
int main() {
  // Create a listening socket
  int listeningSocket = socket(AF_INET, SOCK_STREAM, 0);
  if (listeningSocket < 0) {
    perror("Error creating listening socket");
    return 1;
  }

  // Bind the listening socket to the Sherlock Holmes port
  struct sockaddr_in listeningAddress;
  memset(&listeningAddress, 0, sizeof(listeningAddress));
  listeningAddress.sin_family = AF_INET;
  listeningAddress.sin_addr.s_addr = htonl(INADDR_ANY);
  listeningAddress.sin_port = htons(PORT);
  if (bind(listeningSocket, (struct sockaddr *) &listeningAddress, sizeof(listeningAddress)) < 0) {
    perror("Error binding listening socket");
    return 1;
  }

  // Listen for incoming client connections
  if (listen(listeningSocket, 5) < 0) {
    perror("Error listening for client connections");
    return 1;
  }

  // Accept incoming client connections
  while (1) {
    int clientSocket = accept(listeningSocket, NULL, NULL);
    if (clientSocket < 0) {
      perror("Error accepting client connection");
      continue;
    }

    // Handle the client request
    handleClient(clientSocket);
  }

  // Close the listening socket
  close(listeningSocket);

  return 0;
}