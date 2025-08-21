//LLAMA2-13B DATASET v1.0 Category: Port Scanner ; Style: visionary
#include <stdio.h>
#include <string.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define PORT_RANGE 1024

void scan_ports(int sock, char *host) {
  struct sockaddr_in server_addr;
  socklen_t len = sizeof(server_addr);
  int port;

  // Initialize the server address with the host and port
  server_addr.sin_family = AF_INET;
  server_addr.sin_port = htons(0);
  inet_pton(AF_INET, host, &server_addr.sin_addr);

  // Scan the port range for open ports
  for (port = 1; port < PORT_RANGE; port++) {
    // Create a socket
    sock = socket(AF_INET, SOCK_STREAM, 0);
    if (sock < 0) {
      perror("Socket creation failed");
      continue;
    }

    // Connect to the server
    if (connect(sock, (struct sockaddr *)&server_addr, len) < 0) {
      perror("Connection failed");
      close(sock);
      continue;
    }

    // Send a packet and wait for a response
    char packet[1024];
    memset(packet, 0, sizeof(packet));
    send(sock, packet, 1024, 0);
    recv(sock, packet, 1024, 0);

    // Check if the port is open
    if (packet[0] == 1) {
      printf("Port %d is open\n", ntohs(server_addr.sin_port));
    }

    // Close the socket
    close(sock);
  }
}

int main() {
  char host[] = "192.168.1.1"; // Replace with the IP address of the target machine
  scan_ports(0, host);
  return 0;
}