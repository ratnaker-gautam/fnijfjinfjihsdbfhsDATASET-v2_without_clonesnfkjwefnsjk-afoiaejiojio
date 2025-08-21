//LLAMA2-13B DATASET v1.0 Category: Port Scanner ; Style: relaxed
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define PORT_RANGE 1024  // range of ports to scan (1024-65535)

int main(void) {
  int sock, port, i;
  struct sockaddr_in server_addr;
  char *host_name;

  // Create a socket
  sock = socket(AF_INET, SOCK_STREAM, 0);
  if (sock < 0) {
    perror("socket creation failed");
    exit(EXIT_FAILURE);
  }

  // Set the hostname and port range
  host_name = "example.com"; // replace with the hostname you want to scan
  port = 1024; // start port number
  i = PORT_RANGE; // range of ports to scan

  // Loop through the port range
  while (i > 0) {
    // Create a sockaddr_in structure for the host and port
    server_addr.sin_family = AF_INET;
    server_addr.sin_addr.s_addr = inet_addr(host_name);
    server_addr.sin_port = htons(port);

    // Connect to the host and port
    if (connect(sock, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
      perror("connection failed");
      exit(EXIT_FAILURE);
    }

    // Send a message to the server
    char message[] = "Hello, port scan!";
    send(sock, message, strlen(message), 0);

    // Receive a message from the server
    char buffer[1024];
    recv(sock, buffer, 1024, 0);

    // Print the received message
    printf("Received message from %s:%d: %s\n", host_name, port, buffer);

    // Decrement the port number and check if it's within the range
    port--;
    if (port < 0) {
      break;
    }
  }

  // Close the socket
  close(sock);

  return 0;
}