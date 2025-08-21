//Gemma-7B DATASET v1.0 Category: Port Scanner ; Style: configurable
#include <stdio.h>
#include <netdb.h>
#include <sys/socket.h>
#include <unistd.h>

#define PORT_RANGE_START 1
#define PORT_RANGE_END 65535

int main() {
  int sockfd, port, target_port, err, scan_results = 0;
  char buf[1024];

  // Define the target IP address
  char target_ip[] = "192.168.1.1";

  // Iterate over the port range
  for (port = PORT_RANGE_START; port <= PORT_RANGE_END; port++) {
    target_port = port;

    // Create a socket
    sockfd = socket(AF_INET, SOCK_STREAM, htons(port));

    // Connect to the target port
    struct sockaddr_in servaddr;
    servaddr.sin_port = htons(target_port);
    servaddr.sin_family = AF_INET;
    servaddr.sin_addr.s_addr = inet_addr(target_ip);
    err = connect(sockfd, (struct sockaddr *)&servaddr, sizeof(servaddr));

    // Check if the connection was successful
    if (err == 0) {
      // Send a message to the server
      write(sockfd, "Hello, world!", 13);

      // Receive a message from the server
      read(sockfd, buf, 1024);

      // Print the results
      printf("Port %d: Received message: %s\n", target_port, buf);

      scan_results++;
    }

    // Close the socket
    close(sockfd);
  }

  // Print the number of ports scanned
  printf("Total ports scanned: %d\n", scan_results);

  return 0;
}