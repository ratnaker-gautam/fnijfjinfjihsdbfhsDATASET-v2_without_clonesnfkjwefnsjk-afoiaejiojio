//LLAMA2-13B DATASET v1.0 Category: Port Scanner ; Style: brave
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define PORT_RANGE 1024

int main(void) {
  int sock, port;
  struct sockaddr_in server;
  char buffer[256];

  // Create a socket
  sock = socket(AF_INET, SOCK_STREAM, 0);
  if (sock < 0) {
    perror("socket() failed");
    exit(1);
  }

  // Set up the server address
  server.sin_family = AF_INET;
  server.sin_addr.s_addr = INADDR_ANY;
  server.sin_port = htons(0);

  // Bind the socket to a specific port
  if (bind(sock, (struct sockaddr*)&server, sizeof(server)) < 0) {
    perror("bind() failed");
    exit(1);
  }

  // Listen for incoming connections
  if (listen(sock, PORT_RANGE) < 0) {
    perror("listen() failed");
    exit(1);
  }

  printf("Listening for incoming connections...\n");

  while (1) {
    // Accept an incoming connection
    if ((port = accept(sock, NULL, NULL)) < 0) {
      perror("accept() failed");
      continue;
    }

    // Print the client's IP address and port number
    printf("Connected from: %s port %d\n",
           inet_ntoa(server.sin_addr), ntohs(server.sin_port));

    // Send a brave message back to the client
    send(port, "Brave knight here! \0", 13, 0);

    // Close the connection
    close(port);
  }

  return 0;
}