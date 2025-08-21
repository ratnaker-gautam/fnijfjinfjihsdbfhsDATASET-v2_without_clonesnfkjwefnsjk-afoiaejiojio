//LLAMA2-13B DATASET v1.0 Category: Port Scanner ; Style: systematic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define PORT_RANGE 1024 // range of ports to scan, starting from 1024
#define MAX_CONNECTIONS 50 // maximum number of connections to establish

int main(int argc, char *argv[]) {
  if (argc < 2) {
    printf("Usage: %s <IP_ADDRESS>\n", argv[0]);
    return 1;
  }

  // create a socket
  int sock = socket(AF_INET, SOCK_STREAM, 0);
  if (sock < 0) {
    perror("socket failed");
    return 1;
  }

  // set IP address and port range
  struct sockaddr_in server_addr;
  memset(&server_addr, 0, sizeof(server_addr));
  server_addr.sin_family = AF_INET;
  server_addr.sin_port = htons(PORT_RANGE);
  inet_pton(AF_INET, argv[1], &server_addr.sin_addr);

  // connect to the server
  if (connect(sock, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
    perror("connect failed");
    return 1;
  }

  // create a list of ports to scan
  struct port_range {
    int start;
    int end;
  } ports[MAX_CONNECTIONS];

  // populate the list of ports to scan
  for (int i = 0; i < MAX_CONNECTIONS; i++) {
    ports[i].start = PORT_RANGE + i * 10;
    ports[i].end = ports[i].start + 10;
  }

  // iterate over the list of ports to scan
  for (int i = 0; i < MAX_CONNECTIONS; i++) {
    int port = ports[i].start;
    while (port <= ports[i].end) {
      // try to connect to the port
      struct sockaddr_in client_addr;
      memset(&client_addr, 0, sizeof(client_addr));
      client_addr.sin_family = AF_INET;
      client_addr.sin_port = htons(port);
      inet_pton(AF_INET, "127.0.0.1", &client_addr.sin_addr);

      // establish the connection
      int client_sock = socket(AF_INET, SOCK_STREAM, 0);
      if (client_sock < 0) {
        perror("socket failed");
        continue;
      }

      // check if the connection is successful
      if (connect(client_sock, (struct sockaddr *)&client_addr, sizeof(client_addr)) < 0) {
        perror("connect failed");
        close(client_sock);
        continue;
      }

      // print the open port
      printf("Port %d is open\n", port);

      // close the connection
      close(client_sock);
    }
  }

  // close the socket
  close(sock);

  return 0;
}