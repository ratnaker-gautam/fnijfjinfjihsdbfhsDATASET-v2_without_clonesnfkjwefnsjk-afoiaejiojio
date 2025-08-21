//Falcon2-11B DATASET v1.0 Category: Interprocess communication ; Style: Linus Torvalds
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

int main(void) {

  int server_fd, new_socket;
  struct sockaddr_in serv_addr;
  char buffer[1024];

  // Create a TCP/IP socket
  server_fd = socket(AF_INET, SOCK_STREAM, 0);
  if (server_fd < 0) {
    perror("ERROR opening socket");
    exit(1);
  }

  // Set up the server address structure
  memset(&serv_addr, 0, sizeof(serv_addr));
  serv_addr.sin_family = AF_INET;
  serv_addr.sin_addr.s_addr = htonl(INADDR_ANY);
  serv_addr.sin_port = htons(12345);

  // Bind the socket to a port number
  if (bind(server_fd, (struct sockaddr*)&serv_addr, sizeof(serv_addr)) < 0) {
    perror("ERROR on binding");
    exit(1);
  }

  // Listen for incoming connections
  listen(server_fd, 5);

  // Accept an incoming connection
  new_socket = accept(server_fd, NULL, NULL);
  if (new_socket < 0) {
    perror("ERROR on accept");
    exit(1);
  }

  // Receive data from the client
  recv(new_socket, buffer, sizeof(buffer), 0);
  printf("Received data: %s\n", buffer);

  // Send data back to the client
  snprintf(buffer, sizeof(buffer), "Hello, %s!\n", "Linus");
  send(new_socket, buffer, sizeof(buffer), 0);

  // Close the socket
  close(new_socket);
  return 0;
}