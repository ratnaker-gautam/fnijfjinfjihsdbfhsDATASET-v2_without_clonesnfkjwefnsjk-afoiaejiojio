//LLAMA2-13B DATASET v1.0 Category: Port Scanner ; Style: lively
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define PORT_RANGE 1024  // range of ports to scan
#define IP_ADDRESS "192.168.1.100" // replace with your desired IP address

int main() {
  // create a socket
  int sock = socket(AF_INET, SOCK_STREAM, 0);
  if (sock < 0) {
    perror("socket() failed");
    exit(EXIT_FAILURE);
  }

  // set the IP address and port number
  struct sockaddr_in server_addr = {
    .sin_family = AF_INET,
    .sin_port = htons(1234),
    .sin_addr.s_addr = inet_addr(IP_ADDRESS)
  };

  // connect to the server
  if (connect(sock, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
    perror("connect() failed");
    exit(EXIT_FAILURE);
  }

  // scan for open ports
  for (int port = 1; port <= PORT_RANGE; port++) {
    struct sockaddr_in client_addr = {
      .sin_family = AF_INET,
      .sin_port = htons(port),
      .sin_addr.s_addr = INADDR_ANY
    };

    // create a socket for the client
    int client_sock = socket(AF_INET, SOCK_STREAM, 0);
    if (client_sock < 0) {
      perror("socket() failed");
      continue;
    }

    // bind the client socket to the current IP address and port
    if (bind(client_sock, (struct sockaddr *)&client_addr, sizeof(client_addr)) < 0) {
      perror("bind() failed");
      close(client_sock);
      continue;
    }

    // listen for incoming connections
    if (listen(client_sock, 3) < 0) {
      perror("listen() failed");
      close(client_sock);
      continue;
    }

    // accept an incoming connection
    int client_fd = accept(client_sock, NULL, NULL);
    if (client_fd < 0) {
      perror("accept() failed");
      close(client_sock);
      continue;
    }

    // check if the port is open or closed
    char buffer[256];
    recv(client_fd, buffer, 256, 0);
    if (strcmp(buffer, "OPEN") == 0) {
      printf("Port %d is OPEN\n", port);
    } else {
      printf("Port %d is CLOSED\n", port);
    }

    // close the client socket
    close(client_fd);
  }

  // close the server socket
  close(sock);

  return 0;
}