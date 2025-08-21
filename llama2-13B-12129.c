//LLAMA2-13B DATASET v1.0 Category: Port Scanner ; Style: relaxed
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define PORT_RANGE 1024  // range of ports to scan (1024-65535)
#define IP_ADDRESS "192.168.1.100" // IP address to scan (can be changed)

void scan_ports(int sock) {
  // iterate through the port range
  for (int i = 1024; i < PORT_RANGE; i++) {
    // create a socket
    sock = socket(AF_INET, SOCK_STREAM, 0);
    if (sock < 0) {
      perror("socket creation failed");
      exit(EXIT_FAILURE);
    }

    // set the IP address and port number
    struct sockaddr_in server_addr;
    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(i);
    inet_pton(AF_INET, IP_ADDRESS, &server_addr.sin_addr);

    // connect to the server
    if (connect(sock, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
      perror("connection failed");
      exit(EXIT_FAILURE);
    }

    // send a request to the server
    char request[] = "Hello, world!";
    send(sock, request, strlen(request), 0);

    // receive a response from the server
    char buffer[1024];
    recv(sock, buffer, 1024, 0);

    // print the response
    printf("Received response from port %d: %s\n", i, buffer);

    // close the socket
    close(sock);
  }
}

int main() {
  // create a socket
  int sock = socket(AF_INET, SOCK_STREAM, 0);
  if (sock < 0) {
    perror("socket creation failed");
    exit(EXIT_FAILURE);
  }

  // set the IP address and port number
  struct sockaddr_in server_addr;
  server_addr.sin_family = AF_INET;
  server_addr.sin_port = htons(8080);
  inet_pton(AF_INET, IP_ADDRESS, &server_addr.sin_addr);

  // connect to the server
  if (connect(sock, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
    perror("connection failed");
    exit(EXIT_FAILURE);
  }

  // start the scan
  scan_ports(sock);

  // close the socket
  close(sock);

  return 0;
}