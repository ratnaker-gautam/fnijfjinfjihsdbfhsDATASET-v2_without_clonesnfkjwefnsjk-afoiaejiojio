//LLAMA2-13B DATASET v1.0 Category: Port Scanner ; Style: grateful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define PORT_RANGE 1024  // range of ports to scan

int main(void) {
  // create a socket
  int sock = socket(AF_INET, SOCK_STREAM, 0);
  if (sock < 0) {
    perror("socket creation failed");
    return 1;
  }

  // set address family and address
  struct sockaddr_in server_addr = {
    .sin_family = AF_INET,
    .sin_port = htons(0),
    .sin_addr.s_addr = INADDR_ANY
  };

  // bind the socket to the address and port
  if (bind(sock, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
    perror("bind failed");
    return 1;
  }

  // listen for incoming connections
  if (listen(sock, 10) < 0) {
    perror("listen failed");
    return 1;
  }

  // iterate over the port range
  for (int i = 1; i <= PORT_RANGE; i++) {
    // create a new socket for each port
    int client_sock = socket(AF_INET, SOCK_STREAM, 0);
    if (client_sock < 0) {
      perror("socket creation failed");
      continue;
    }

    // connect to the server on the current port
    struct sockaddr_in client_addr = {
      .sin_family = AF_INET,
      .sin_port = htons(i),
      .sin_addr.s_addr = INADDR_ANY
    };
    if (connect(client_sock, (struct sockaddr *)&client_addr, sizeof(client_addr)) < 0) {
      perror("connect failed");
      close(client_sock);
      continue;
    }

    // send a greeting message to the client
    char greeting[] = "Hello, dear client! Thank you for connecting!";
    send(client_sock, greeting, strlen(greeting), 0);

    // receive a message from the client
    char buffer[1024];
    recv(client_sock, buffer, 1024, 0);

    // print the received message
    printf("Received message from client: %s\n", buffer);

    // close the socket and move on to the next port
    close(client_sock);
  }

  // close the listening socket
  close(sock);

  return 0;
}