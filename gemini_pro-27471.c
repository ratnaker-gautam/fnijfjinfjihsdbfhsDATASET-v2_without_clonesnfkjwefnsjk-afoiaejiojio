//GEMINI-pro DATASET v1.0 Category: TCP/IP Programming ; Style: puzzling
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <unistd.h>

// All the numeric constants used in the program
#define PORT 5235
#define IP_ADDRESS "127.0.0.1"
#define BUFFER_SIZE 128

// The main function where the program starts executing
int main() {

  // Declaring the variables used in the program
  int serverSocket, clientSocket;
  struct sockaddr_in serverAddress, clientAddress;
  char buffer[BUFFER_SIZE];
  int addrlen = sizeof(clientAddress);

  // Creating the server socket
  serverSocket = socket(AF_INET, SOCK_STREAM, 0);
  if (serverSocket == -1) {
    printf("Could not create the server socket\n");
    return 1;
  }

  // Setting up the server address
  serverAddress.sin_family = AF_INET;
  serverAddress.sin_port = htons(PORT);
  serverAddress.sin_addr.s_addr = inet_addr(IP_ADDRESS);

  // Binding the server socket to the server address
  if (bind(serverSocket, (struct sockaddr *)&serverAddress, sizeof(serverAddress)) == -1) {
    printf("Could not bind the server socket to the server address\n");
    return 1;
  }

  // Listening to the server socket
  if (listen(serverSocket, 5) == -1) {
    printf("Could not listen to the server socket\n");
    return 1;
  }

  // Accepting connections from clients
  while (1) {
    clientSocket = accept(serverSocket, (struct sockaddr *)&clientAddress, &addrlen);
    if (clientSocket == -1) {
      printf("Could not accept a connection from a client\n");
      return 1;
    }

    // Receiving messages from the client
    while (1) {
      int num_bytes_received = recv(clientSocket, buffer, BUFFER_SIZE, 0);
      if (num_bytes_received == -1) {
        printf("Could not receive a message from the client\n");
        break;
      } else if (num_bytes_received == 0) {
        printf("The client has closed the connection\n");
        break;
      }

      // Printing the received message
      printf("Received: %s\n", buffer);

      // Sending a response to the client
      if (send(clientSocket, buffer, num_bytes_received, 0) == -1) {
        printf("Could not send a response to the client\n");
        break;
      }
    }

    // Closing the client socket
    close(clientSocket);
  }

  // Closing the server socket
  close(serverSocket);

  return 0;
}