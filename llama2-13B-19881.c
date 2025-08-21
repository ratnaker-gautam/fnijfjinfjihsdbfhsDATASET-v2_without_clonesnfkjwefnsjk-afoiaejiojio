//LLAMA2-13B DATASET v1.0 Category: Port Scanner ; Style: recursive
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <arpa/inet.h>
#include <netinet/in.h>
#include <sys/select.h>

#define PORT_RANGE 1024

void scan_ports(int sock, int start, int end) {
  int i, j, found = 0;
  struct sockaddr_in serv_addr;
  socklen_t sin_len = sizeof(serv_addr);
  char *ip = "127.0.0.1"; // replace with your desired IP address

  // Create a socket
  sock = socket(AF_INET, SOCK_STREAM, 0);
  if (sock < 0) {
    perror("socket creation failed");
    exit(EXIT_FAILURE);
  }

  // Set address and port number
  memset(&serv_addr, 0, sin_len);
  serv_addr.sin_family = AF_INET;
  serv_addr.sin_addr.s_addr = inet_addr(ip);
  serv_addr.sin_port = htons(start);

  // Connect to the server
  if (connect(sock, (struct sockaddr *)&serv_addr, sin_len) < 0) {
    perror("connection failed");
    exit(EXIT_FAILURE);
  }

  // Send a SYN packet to the server
  send(sock, "SYN", 3, 0);

  // Enter the main loop
  while (1) {
    // Receive a response from the server
    char buff[1024];
    recv(sock, buff, 1024, 0);

    // Check if the response is a SYN-ACK
    if (buff[0] == 'S' && buff[1] == 'Y' && buff[2] == 'N' && buff[3] == 'A' && buff[4] == 'CK') {
      found = 1;
      break;
    }

    // If we haven't found a SYN-ACK, try the next port
    if (!found) {
      start++;
      if (start > end) {
        break;
      }
      serv_addr.sin_port = htons(start);
      connect(sock, (struct sockaddr *)&serv_addr, sin_len);
      send(sock, "SYN", 3, 0);
    }
  }

  // Close the socket
  close(sock);
}

int main() {
  int sock, port;

  // Create a socket
  sock = socket(AF_INET, SOCK_STREAM, 0);
  if (sock < 0) {
    perror("socket creation failed");
    exit(EXIT_FAILURE);
  }

  // Set address and port number
  port = 22; // replace with your desired port number
  struct sockaddr_in serv_addr;
  serv_addr.sin_family = AF_INET;
  serv_addr.sin_addr.s_addr = inet_addr("127.0.0.1"); // replace with your desired IP address
  serv_addr.sin_port = htons(port);

  // Connect to the server
  if (connect(sock, (struct sockaddr *)&serv_addr, sizeof(serv_addr)) < 0) {
    perror("connection failed");
    exit(EXIT_FAILURE);
  }

  // Start the port scanning loop
  scan_ports(sock, 1, 65535);

  return 0;
}