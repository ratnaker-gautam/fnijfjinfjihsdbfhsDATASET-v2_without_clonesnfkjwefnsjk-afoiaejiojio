//LLAMA2-13B DATASET v1.0 Category: Port Scanner ; Style: invasive
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define PORT_RANGE 1024-65535

int main(int argc, char *argv[]) {
  int sock, port;
  struct sockaddr_in server_addr;
  char buffer[256];

  // Create a socket
  sock = socket(AF_INET, SOCK_STREAM, 0);
  if (sock < 0) {
    perror("socket creation failed");
    exit(1);
  }

  // Set the target host and port range
  server_addr.sin_family = AF_INET;
  server_addr.sin_addr.s_addr = inet_addr("192.168.1.1"); // Replace with target host
  server_addr.sin_port = htons(1024); // Replace with start port
  port = ntohs(server_addr.sin_port);

  // Scan the port range
  for (int i = port; i <= PORT_RANGE; i++) {
    // Connect to the target host on the current port
    if (connect(sock, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
      perror("connect failed");
      continue;
    }

    // Send a request to the target host
    send(sock, "Hello, target host!", 13, 0);

    // Receive a response from the target host
    recv(sock, buffer, 256, 0);

    // Print the open port and response
    printf("Port %d is open. Response: %s\n", i, buffer);

    // Close the connection
    close(sock);
  }

  // Close the socket
  close(sock);

  return 0;
}