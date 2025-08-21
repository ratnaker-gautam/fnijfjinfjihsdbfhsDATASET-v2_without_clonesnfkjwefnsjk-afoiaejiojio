//LLAMA2-13B DATASET v1.0 Category: Port Scanner ; Style: happy
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define PORT_RANGE 1024

int main(void) {
  int sock, port, found = 0;
  struct sockaddr_in server;
  char buffer[1024];

  // Create a socket
  sock = socket(AF_INET, SOCK_STREAM, 0);
  if (sock < 0) {
    perror("socket creation failed");
    exit(EXIT_FAILURE);
  }

  // Set up the server address
  server.sin_family = AF_INET;
  server.sin_port = htons(1234);
  server.sin_addr.s_addr = INADDR_ANY;

  // Bind the socket to the address and port
  if (bind(sock, (struct sockaddr *)&server, sizeof(server)) < 0) {
    perror("binding failed");
    exit(EXIT_FAILURE);
  }

  // Listen for incoming connections
  if (listen(sock, PORT_RANGE) < 0) {
    perror("listening failed");
    exit(EXIT_FAILURE);
  }

  printf("Listening for incoming connections...\n");

  while (1) {
    // Accept an incoming connection
    sock = accept(sock, NULL, NULL);
    if (sock < 0) {
      perror("accept failed");
      exit(EXIT_FAILURE);
    }

    // Print the client's IP address and port
    printf("Connection from %s:%d\n",
           inet_ntoa(server.sin_addr), ntohs(server.sin_port));

    // Read data from the client
    read(sock, buffer, 1024);
    printf("Client message: %s\n", buffer);

    // Send a happy response back to the client
    char *message = "Hello, happy client!";
    send(sock, message, strlen(message), 0);

    // Close the socket
    close(sock);

    // Increment the found count
    found++;

    // Print a happy status message
    printf("Found %d happy clients so far...\n", found);
  }

  return 0;
}