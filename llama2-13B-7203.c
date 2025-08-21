//LLAMA2-13B DATASET v1.0 Category: Port Scanner ; Style: complete
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define PORT_RANGE 1024  // range of ports to scan
#define BUFFER_SIZE 1024 // buffer size for reading and writing

int main(int argc, char *argv[]) {
  if (argc < 2) {
    printf("Usage: %s <IP address>\n", argv[0]);
    return 1;
  }

  // create a socket
  int sock = socket(AF_INET, SOCK_STREAM, 0);
  if (sock < 0) {
    perror("socket creation failed");
    return 1;
  }

  // set the IP address and port range
  struct sockaddr_in server_addr;
  memset(&server_addr, 0, sizeof(server_addr));
  server_addr.sin_family = AF_INET;
  server_addr.sin_port = htons(0); // any available port
  inet_pton(AF_INET, argv[1], &server_addr.sin_addr);

  // set the buffer size for reading and writing
  setvbuf(stdout, NULL, _IONBF, BUFFER_SIZE);
  setvbuf(stdin, NULL, _IONBF, BUFFER_SIZE);

  // scan the specified IP address and port range
  for (int i = 1; i <= PORT_RANGE; i++) {
    // construct the socket address for the current port
    server_addr.sin_port = htons(i);

    // connect to the server on the current port
    if (connect(sock, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
      perror("connect failed");
      continue;
    }

    // send a SYN packet to the server to initiate the connection
    send(sock, "SYN", 3, 0);

    // wait for the server to respond with a SYN-ACK packet
    char buffer[BUFFER_SIZE];
    recv(sock, buffer, BUFFER_SIZE, 0);

    // check if the server responded with a SYN-ACK packet
    if (buffer[0] != 'S' || buffer[1] != 'Y' || buffer[2] != 'N' || buffer[3] != 'A' || buffer[4] != 'CK') {
      printf("Failed to connect to port %d on %s\n", i, argv[1]);
      continue;
    }

    // send an ACK packet to the server to complete the connection
    send(sock, "ACK", 4, 0);

    // wait for the server to respond with data
    recv(sock, buffer, BUFFER_SIZE, 0);

    // print the server's response
    printf("Server response: %s\n", buffer);
  }

  // close the socket
  close(sock);

  return 0;
}