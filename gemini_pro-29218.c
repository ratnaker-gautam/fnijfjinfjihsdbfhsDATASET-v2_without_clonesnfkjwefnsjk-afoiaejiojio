//GEMINI-pro DATASET v1.0 Category: Port Scanner ; Style: post-apocalyptic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <unistd.h>
#include <arpa/inet.h>

int main(int argc, char *argv[]) {
  if (argc < 2) {
    printf("Usage: %s <target IP>\n", argv[0]);
    return 1;
  }

  // Start the search from the beginning of the IP range
  unsigned long start_ip = inet_addr(argv[1]);

  // End the search at the end of the IP range
  unsigned long end_ip = start_ip + 65535;

  // Create a socket for scanning
  int sock = socket(AF_INET, SOCK_STREAM, 0);

  // Set the socket timeout to 1 second
  struct timeval timeout;
  timeout.tv_sec = 1;
  timeout.tv_usec = 0;
  setsockopt(sock, SOL_SOCKET, SO_RCVTIMEO, &timeout, sizeof(timeout));

  // Start scanning
  struct sockaddr_in addr;
  addr.sin_family = AF_INET;
  addr.sin_port = htons(22);

  for (unsigned long ip = start_ip; ip <= end_ip; ip++) {
    addr.sin_addr.s_addr = ip;

    // Attempt to connect to the port
    if (connect(sock, (struct sockaddr *)&addr, sizeof(addr)) == 0) {
      printf("Port 22 open at %s\n", inet_ntoa(addr.sin_addr));
    }

    // Close the connection
    close(sock);

    // Create a new socket for the next scan
    sock = socket(AF_INET, SOCK_STREAM, 0);

    // Set the socket timeout
    setsockopt(sock, SOL_SOCKET, SO_RCVTIMEO, &timeout, sizeof(timeout));
  }

  // Close the socket
  close(sock);

  return 0;
}