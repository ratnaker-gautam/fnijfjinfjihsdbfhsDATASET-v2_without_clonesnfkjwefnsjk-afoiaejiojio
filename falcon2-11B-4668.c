//Falcon2-11B DATASET v1.0 Category: TCP/IP Programming ; Style: multivariable
#include <stdio.h>
#include <sys/socket.h>
#include <arpa/inet.h>
#include <string.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/wait.h>
#include <netdb.h>
#include <signal.h>

#define BUFFER_SIZE 1024
#define PORT 8080

int main() {
  int listenSocket;
  int connSocket;
  struct sockaddr_in address;
  int addrlen = sizeof(address);
  char buffer[BUFFER_SIZE];
  int n;

  // Create a socket for listening
  listenSocket = socket(AF_INET, SOCK_STREAM, 0);

  // Fill in the address structure
  address.sin_family = AF_INET;
  address.sin_addr.s_addr = INADDR_ANY;
  address.sin_port = htons(PORT);

  // Tell the kernel to start listening for connections
  bind(listenSocket, (struct sockaddr *)&address, sizeof(address));

  // Allow up to 5 connections to queue up
  listen(listenSocket, 5);

  // Accept a new connection
  connSocket = accept(listenSocket, (struct sockaddr *)&address, (socklen_t*)&addrlen);

  // Handle incoming connections
  while (1) {
    // Read from the client
    n = read(connSocket, buffer, BUFFER_SIZE);

    // Echo back whatever was sent
    write(connSocket, buffer, n);
  }

  close(listenSocket);
  close(connSocket);

  return 0;
}