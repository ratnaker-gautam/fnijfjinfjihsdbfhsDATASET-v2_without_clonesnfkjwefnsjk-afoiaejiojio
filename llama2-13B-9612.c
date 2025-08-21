//LLAMA2-13B DATASET v1.0 Category: Port Scanner ; Style: puzzling
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define PORT_RANGE 1024

void print_ports(int start, int end) {
  for (int i = start; i <= end; i++) {
    if (i == 0 || i == 65535) continue;
    printf("%d ", i);
  }
  printf("\n");
}

int main() {
  int sock = socket(AF_INET, SOCK_STREAM, 0);
  if (sock < 0) {
    perror("socket failed");
    return 1;
  }

  struct sockaddr_in server_addr = {
    .sin_family = AF_INET,
    .sin_port = htons(0),
    .sin_addr.s_addr = INADDR_ANY
  };

  if (bind(sock, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
    perror("bind failed");
    return 1;
  }

  listen(sock, 5);

  int client_sock = accept(sock, NULL, NULL);
  if (client_sock < 0) {
    perror("accept failed");
    return 1;
  }

  char buffer[1024];
  int bytes_read = read(client_sock, buffer, 1024);
  if (bytes_read < 0) {
    perror("read failed");
    return 1;
  }

  // The magic begins here!
  // The buffer contains a string that looks like this:
  // "127.0.0.1:8080,127.0.0.1:8081,...,"
  // where the comma-separated list of ports is the client's desired port range.
  // We'll extract the list of ports and scan them one by one.
  char *port_list = strtok(buffer, ",");
  while (port_list != NULL) {
    int port = atoi(port_list);
    if (port < 0 || port > 65535) {
      printf("Invalid port %d\n", port);
      continue;
    }
    // Scan the port and print the result.
    printf("Scanning port %d...", port);
    sock = socket(AF_INET, SOCK_STREAM, 0);
    if (sock < 0) {
      perror("socket failed");
      continue;
    }
    struct sockaddr_in client_addr = {
      .sin_family = AF_INET,
      .sin_port = htons(port),
      .sin_addr.s_addr = INADDR_ANY
    };
    connect(sock, (struct sockaddr *)&client_addr, sizeof(client_addr));
    char buffer2[1024];
    bytes_read = read(sock, buffer2, 1024);
    if (bytes_read < 0) {
      perror("read failed");
      continue;
    }
    printf("Open\n");
    // Do something with the open connection...
    close(sock);
  }

  close(client_sock);
  return 0;
}