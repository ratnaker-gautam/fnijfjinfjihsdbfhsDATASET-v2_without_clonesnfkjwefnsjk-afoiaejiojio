//LLAMA2-13B DATASET v1.0 Category: Port Scanner ; Style: complete
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define PORT_RANGE 1024
#define MAX_HOST_LENGTH 256

int main(int argc, char *argv[]) {
  if (argc < 2) {
    printf("Usage: %s <host_ip>\n", argv[0]);
    return 1;
  }

  int sock = socket(AF_INET, SOCK_STREAM, 0);
  if (sock < 0) {
    perror("socket() failed");
    return 1;
  }

  struct sockaddr_in server_addr;
  memset(&server_addr, 0, sizeof(server_addr));
  server_addr.sin_family = AF_INET;
  server_addr.sin_port = htons(80); // default port 80
  inet_pton(AF_INET, argv[1], &server_addr.sin_addr);

  // iterate over the port range
  for (int i = 1; i <= PORT_RANGE; i++) {
    // construct the socket address
    struct sockaddr_in client_addr;
    memset(&client_addr, 0, sizeof(client_addr));
    client_addr.sin_family = AF_INET;
    client_addr.sin_port = htons(i);
    client_addr.sin_addr = server_addr.sin_addr;

    // connect to the server
    if (connect(sock, (struct sockaddr *)&client_addr, sizeof(client_addr)) < 0) {
      perror("connect() failed");
      continue;
    }

    // send a SYN packet to the server
    char packet[2048];
    memset(packet, 0, 2048);
    packet[0] = 0x48; // SYN packet
    packet[1] = 0x00;
    packet[2] = 0x00;
    packet[3] = 0x00;
    send(sock, packet, 4, 0);

    // receive the response from the server
    char buffer[2048];
    recv(sock, buffer, 2048, 0);

    // print the response
    printf("Response from port %d: %s\n", i, buffer);

    // close the socket
    close(sock);
  }

  return 0;
}