//LLAMA2-13B DATASET v1.0 Category: Port Scanner ; Style: standalone
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define PORT_RANGE 1024 // range of ports to scan (1-65535)
#define MAX_HOSTS 100 // maximum number of hosts to scan
#define BUFFER_SIZE 1024 // buffer size for reading and writing

int main(int argc, char *argv[]) {
  int sock, port, hosts = 0;
  struct sockaddr_in server;
  char buffer[BUFFER_SIZE];

  // check if there are any command line arguments
  if (argc < 2) {
    printf("Usage: %s <host_ip>\n", argv[0]);
    return 1;
  }

  // create a socket
  sock = socket(AF_INET, SOCK_STREAM, 0);
  if (sock < 0) {
    perror("socket creation failed");
    exit(1);
  }

  // set the IP address and port number for the server
  server.sin_family = AF_INET;
  server.sin_addr.s_addr = inet_addr(argv[1]);
  server.sin_port = htons(PORT_RANGE);

  // connect to the server
  if (connect(sock, (struct sockaddr *)&server, sizeof(server)) < 0) {
    perror("connect failed");
    exit(1);
  }

  // scan the range of ports on the host
  for (port = 1; port <= PORT_RANGE; port++) {
    // send a SYN packet to the server to check if it's open
    if (send(sock, "SYN", 3, 0) < 0) {
      perror("send failed");
      exit(1);
    }

    // receive the response from the server
    recv(sock, buffer, BUFFER_SIZE, 0);

    // check if the port is open
    if (buffer[0] == '1' && buffer[1] == 'S') {
      printf("Port %d is open on %s\n", port, argv[1]);
      hosts++;
    }
  }

  // close the socket
  close(sock);

  // print the number of open ports found
  printf("Found %d open ports on %s\n", hosts, argv[1]);

  return 0;
}