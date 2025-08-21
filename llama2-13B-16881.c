//LLAMA2-13B DATASET v1.0 Category: Port Scanner ; Style: recursive
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define PORT_RANGE 1024  // range of ports to scan

int main(int argc, char *argv[]) {
  if (argc < 2) {
    printf("Usage: %s <IP_ Address>\n", argv[0]);
    return 1;
  }

  int sock = socket(AF_INET, SOCK_STREAM, 0);
  if (sock < 0) {
    perror("socket creation failed");
    return 2;
  }

  struct sockaddr_in server_addr;
  memset(&server_addr, 0, sizeof(server_addr));
  server_addr.sin_family = AF_INET;
  server_addr.sin_port = htons(0); // use random open port
  inet_pton(AF_INET, argv[1], &server_addr.sin_addr);

  printf("Scanning IP address: %s...\n", argv[1]);

  int current_port = 1; // start from port 1
  int highest_port = PORT_RANGE; // set highest port to be scanned

  while (current_port <= highest_port) {
    // create a socket for each port to be scanned
    int socket_tmp = socket(AF_INET, SOCK_STREAM, 0);
    if (socket_tmp < 0) {
      perror("socket creation failed");
      return 2;
    }

    // bind the socket to the current port and IP address
    server_addr.sin_port = htons(current_port);
    if (bind(socket_tmp, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
      perror("binding failed");
      close(socket_tmp);
      continue;
    }

    // listen for incoming connections
    if (listen(socket_tmp, 3) < 0) {
      perror("listening failed");
      close(socket_tmp);
      continue;
    }

    // accept an incoming connection
    int client_sock = accept(socket_tmp, NULL, NULL);
    if (client_sock < 0) {
      perror("accept failed");
      close(socket_tmp);
      continue;
    }

    // send a message to the client
    char message[] = "Hello, client!";
    send(client_sock, message, strlen(message), 0);

    // close the client socket
    close(client_sock);

    // increment current port
    current_port++;

    if (current_port >= highest_port) {
      break;
    }
  }

  close(sock);

  return 0;
}