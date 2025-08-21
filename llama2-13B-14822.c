//LLAMA2-13B DATASET v1.0 Category: Port Scanner ; Style: lively
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define PORT_RANGE 1024  // range of ports to scan (1-65535)

// function to scan a port and print the results
void scan_port(int port) {
  struct sockaddr_in server;
  socklen_t server_len = sizeof(server);
  int client_fd;
  char buffer[256];

  // create a socket
  if ((client_fd = socket(AF_INET, SOCK_STREAM, 0)) < 0) {
    perror("socket() failed");
    return;
  }

  // set address and port number
  server.sin_family = AF_INET;
  server.sin_port = htons(port);
  inet_pton(AF_INET, "127.0.0.1", &server.sin_addr);

  // connect to the server
  if (connect(client_fd, (struct sockaddr *)&server, server_len) < 0) {
    perror("connect() failed");
    close(client_fd);
    return;
  }

  // send a request to the server
  send(client_fd, "GET / HTTP/1.1\r\n", 28, 0);

  // receive the response from the server
  recv(client_fd, buffer, 256, 0);

  // print the response
  printf("Received response from %d: %s\n", port, buffer);

  // close the socket
  close(client_fd);
}

int main() {
  // start scanning from port 1 to 65535
  for (int port = 1; port < PORT_RANGE; port++) {
    scan_port(port);
  }

  return 0;
}