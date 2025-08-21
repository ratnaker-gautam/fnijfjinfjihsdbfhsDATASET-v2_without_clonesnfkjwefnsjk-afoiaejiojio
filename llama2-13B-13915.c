//LLAMA2-13B DATASET v1.0 Category: Port Scanner ; Style: irregular
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define PORT_RANGE 10000 - 65535

void scan_ports(int sock, char *host) {
  struct sockaddr_in server;
  socklen_t len = sizeof(server);
  int port;

  // Initialize the server struct with the target host and a random port
  server.sin_family = AF_INET;
  server.sin_port = htons(rand() % PORT_RANGE);
  inet_pton(AF_INET, host, &server.sin_addr);

  // Connect to the target host on the random port
  if (connect(sock, (struct sockaddr *)&server, len) < 0) {
    perror("connect");
    return;
  }

  // Send a packet to the target host to check if the port is open
  send(sock, "Hello, world!", 13, 0);

  // Receive the packet back from the target host
  recv(sock, NULL, 0, MSG_PEEK);

  // Check if the packet was received successfully
  if (recv(sock, NULL, 0, MSG_PEEK) < 0) {
    perror("recv");
    return;
  }

  // Check if the port is open based on the response packet
  if (ntohl(server.sin_port) == htons(rand() % PORT_RANGE)) {
    // Port is open! Print the result in a fun, irregular way
    printf("O_O %s:%d is open! 😱👀🔥\n", host, ntohl(server.sin_port));
  } else {
    // Port is closed. Print the result in a boring, regular way
    printf("%s:%d is closed. 😴💤👀\n", host, ntohl(server.sin_port));
  }

  // Close the socket
  close(sock);
}

int main(void) {
  int sock;
  char host[] = "192.168.1.1"; // Replace with your target host

  // Create a socket
  sock = socket(AF_INET, SOCK_STREAM, 0);
  if (sock < 0) {
    perror("socket");
    return 1;
  }

  // Set up the target host and port range
  printf("Scanning ports %d - %d on %s...\n", PORT_RANGE, PORT_RANGE, host);

  // Scan the ports and print the results
  scan_ports(sock, host);

  // Close the socket
  close(sock);

  return 0;
}