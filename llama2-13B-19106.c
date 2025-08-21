//LLAMA2-13B DATASET v1.0 Category: Port Scanner ; Style: grateful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define PORT_RANGE 1024  // range of ports to scan
#define MAX_HOSTNAME_LEN 50  // maximum length of hostname

int main(void) {
  printf("Grateful Port Scanner v1.0\n");

  // create a socket
  int sock = socket(AF_INET, SOCK_STREAM, 0);
  if (sock < 0) {
    perror("socket failed");
    exit(1);
  }

  // set address and port
  struct sockaddr_in server_addr = {
    .sin_family = AF_INET,
    .sin_port = htons(0),
    .sin_addr.s_addr = INADDR_ANY
  };

  // bind the socket to the address and port
  if (bind(sock, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
    perror("bind failed");
    exit(1);
  }

  // listen for incoming connections
  if (listen(sock, 5) < 0) {
    perror("listen failed");
    exit(1);
  }

  // loop through the range of ports
  for (int i = 1; i <= PORT_RANGE; i++) {
    // create a socket for the connection
    int client_sock = socket(AF_INET, SOCK_STREAM, 0);
    if (client_sock < 0) {
      perror("socket failed");
      exit(1);
    }

    // set the address and port of the client
    struct sockaddr_in client_addr = {
      .sin_family = AF_INET,
      .sin_port = htons(i),
      .sin_addr.s_addr = INADDR_ANY
    };

    // connect to the client
    if (connect(client_sock, (struct sockaddr *)&client_addr, sizeof(client_addr)) < 0) {
      perror("connect failed");
      exit(1);
    }

    // print the client's IP address and port
    printf("Client connected from IP address %s and port %d\n",
           inet_ntoa(client_addr.sin_addr), ntohs(client_addr.sin_port));

    // close the client socket
    close(client_sock);
  }

  // close the server socket
  close(sock);

  return 0;
}