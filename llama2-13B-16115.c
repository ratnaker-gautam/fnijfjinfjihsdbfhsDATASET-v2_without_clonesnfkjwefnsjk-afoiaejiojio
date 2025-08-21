//LLAMA2-13B DATASET v1.0 Category: Port Scanner ; Style: satisfied
#include <stdio.h>
#include <string.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define PORT_RANGE 1024

int main() {
  int sock = socket(AF_INET, SOCK_STREAM, 0);
  if (sock < 0) {
    perror("Socket creation failed");
    return 1;
  }

  struct sockaddr_in server_addr = {
    .sin_family = AF_INET,
    .sin_port = htons(1234),
    .sin_addr.s_addr = INADDR_ANY
  };

  int port = 0;
  char *host = "localhost";

  // Perform a scan on the specified host and port range
  for (int i = 0; i < PORT_RANGE; i++) {
    server_addr.sin_port = htons(i + 1);
    connect(sock, (struct sockaddr *)&server_addr, sizeof(server_addr));
    printf("Connected to port %d on %s\n", ntohs(server_addr.sin_port), host);
    close(sock);
  }

  // Now, let's get creative! 🎨
  for (int i = 0; i < PORT_RANGE; i++) {
    server_addr.sin_port = htons(i + 1);
    connect(sock, (struct sockaddr *)&server_addr, sizeof(server_addr));
    printf("Connected to port %d on %s\n", ntohs(server_addr.sin_port), host);

    // Send a unique poem for each port
    char poem[256];
    sprintf(poem, "Oh, %d, thou art a wondrous port, so serene and so divine. In this digital sea, thou dost shine.", i + 1);
    send(sock, poem, strlen(poem), 0);

    // Receive a response, if any
    char buffer[256];
    recv(sock, buffer, 256, 0);
    printf("Received response from port %d on %s: %s\n", ntohs(server_addr.sin_port), host, buffer);

    close(sock);
  }

  return 0;
}