//LLAMA2-13B DATASET v1.0 Category: Port Scanner ; Style: relaxed
#include <stdio.h>
#include <string.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define PORT_RANGE 1024

void print_scan_results(int sock) {
  socklen_t address_len = sizeof(struct sockaddr_in);
  struct sockaddr_in client_addr;
  char buffer[1024];

  while (1) {
    // Scan the specified port range
    for (int i = 1; i <= PORT_RANGE; i++) {
      // Create a socket
      int sock = socket(AF_INET, SOCK_STREAM, 0);
      if (sock < 0) {
        perror("socket creation failed");
        break;
      }

      // Set address and port
      client_addr.sin_family = AF_INET;
      client_addr.sin_port = htons(i);
      inet_pton(AF_INET, "127.0.0.1", &client_addr.sin_addr);

      // Connect to the address and port
      if (connect(sock, (struct sockaddr *)&client_addr, address_len) < 0) {
        perror("connect failed");
        close(sock);
        continue;
      }

      // Send a request to the server
      send(sock, "GET / HTTP/1.1\r\nHost: 127.0.0.1:1\r\n\r\n", 1024, 0);

      // Receive the response
      recv(sock, buffer, 1024, 0);

      // Print the response
      printf("%d - %s\n", i, buffer);

      // Close the socket
      close(sock);
    }
  }
}

int main() {
  // Create a socket
  int sock = socket(AF_INET, SOCK_STREAM, 0);
  if (sock < 0) {
    perror("socket creation failed");
    return 1;
  }

  // Set address and port
  struct sockaddr_in server_addr = {
    .sin_family = AF_INET,
    .sin_port = htons(1234),
    .sin_addr.s_addr = INADDR_ANY
  };

  // Bind the socket
  if (bind(sock, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
    perror("bind failed");
    close(sock);
    return 1;
  }

  // Listen for incoming connections
  if (listen(sock, 3) < 0) {
    perror("listen failed");
    close(sock);
    return 1;
  }

  // Accept an incoming connection
  socklen_t client_len = sizeof(struct sockaddr_in);
  int client_sock = accept(sock, (struct sockaddr *)&server_addr, &client_len);
  if (client_sock < 0) {
    perror("accept failed");
    close(sock);
    return 1;
  }

  // Start the port scanner
  print_scan_results(client_sock);

  // Close the sockets
  close(sock);
  close(client_sock);

  return 0;
}