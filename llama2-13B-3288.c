//LLAMA2-13B DATASET v1.0 Category: Port Scanner ; Style: surprised
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define PORT_RANGE 1024  // range of ports to scan
#define MAX_HOST_LEN 1024  // maximum length of hostname

int main(void) {
  int sock, port, i;
  struct sockaddr_in server_addr;
  char host_name[MAX_HOST_LEN];

  // create a socket
  sock = socket(AF_INET, SOCK_STREAM, 0);
  if (sock < 0) {
    perror("socket creation failed");
    exit(EXIT_FAILURE);
  }

  // set address family and socket type
  server_addr.sin_family = AF_INET;
  server_addr.sin_port = htons(0);  // random port
  server_addr.sin_addr.s_addr = INADDR_ANY;  // any IP address

  // bind the socket to the address and port
  if (bind(sock, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
    perror("bind failed");
    exit(EXIT_FAILURE);
  }

  // listen for incoming connections
  if (listen(sock, 5) < 0) {
    perror("listen failed");
    exit(EXIT_FAILURE);
  }

  printf("Listening for incoming connections...\n");

  // loop through the range of ports and scan for open ports
  for (i = 1; i <= PORT_RANGE; i++) {
    port = htons(i);
    server_addr.sin_port = port;

    // connect to the port and send a packet
    if (connect(sock, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
      perror("connect failed");
      continue;
    }

    // send a packet and receive a response
    char packet[] = "Hello, world!";
    send(sock, packet, strlen(packet), 0);
    char buffer[1024];
    recv(sock, buffer, 1024, 0);

    // print the response
    printf("Received response from %s:%d: %s\n", inet_ntoa(server_addr.sin_addr), ntohs(port), buffer);

    // close the socket
    close(sock);
  }

  return 0;
}