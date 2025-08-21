//LLAMA2-13B DATASET v1.0 Category: Port Scanner ; Style: introspective
#include <stdio.h>
#include <string.h>
#include <sys/socket.h>
#include <arpa/inet.h>

#define PORT_RANGE 1024 // scan for open ports between 1024 and 65535

int main(void) {
  // create a socket
  int sock = socket(AF_INET, SOCK_STREAM, 0);
  if (sock < 0) {
    perror("socket creation failed");
    return 1;
  }

  // set up the address structure
  struct sockaddr_in server_addr = {
    .sin_family = AF_INET,
    .sin_port = htons(0), // listen for any port
    .sin_addr.s_addr = INADDR_ANY // listen for any IP address
  };

  // bind the socket to the address structure
  if (bind(sock, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
    perror("binding failed");
    return 1;
  }

  // listen for incoming connections
  if (listen(sock, 3) < 0) {
    perror("listening failed");
    return 1;
  }

  // loop through the port range and scan for open ports
  for (int i = 1; i < PORT_RANGE; i++) {
    struct sockaddr_in client_addr = {
      .sin_family = AF_INET,
      .sin_port = htons(i),
      .sin_addr.s_addr = INADDR_ANY
    };

    // create a new socket for the client
    int client_sock = socket(AF_INET, SOCK_STREAM, 0);
    if (client_sock < 0) {
      perror("socket creation failed");
      continue;
    }

    // connect to the client
    if (connect(client_sock, (struct sockaddr *)&client_addr, sizeof(client_addr)) < 0) {
      perror("connecting failed");
      close(client_sock);
      continue;
    }

    // send a SYN packet to the client
    char packet[2048];
    memset(packet, 0, 2048);
    packet[2047] = 0x12; // SYN flag
    send(client_sock, packet, 2048, 0);

    // receive the response from the client
    char response[2048];
    recv(client_sock, response, 2048, 0);

    // check if the port is open or not
    if (response[0] == 0x12) {
      printf("Port %d is open\n", ntohs(client_addr.sin_port));
    } else {
      printf("Port %d is closed\n", ntohs(client_addr.sin_port));
    }

    // close the client socket
    close(client_sock);
  }

  // close the server socket
  close(sock);

  return 0;
}