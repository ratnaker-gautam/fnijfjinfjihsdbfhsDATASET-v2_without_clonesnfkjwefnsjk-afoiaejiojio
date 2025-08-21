//LLAMA2-13B DATASET v1.0 Category: Port Scanner ; Style: active
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define PORT_RANGE 1024 // range of ports to scan
#define BUFFER_SIZE 1024 // buffer size for reading and writing

int main(int argc, char *argv[]) {
  int sock, port;
  struct sockaddr_in server_addr;
  char buffer[BUFFER_SIZE];

  // create socket
  sock = socket(AF_INET, SOCK_STREAM, 0);
  if (sock < 0) {
    perror("socket creation failed");
    exit(EXIT_FAILURE);
  }

  // set address and port
  server_addr.sin_family = AF_INET;
  server_addr.sin_port = htons(0); // any available port
  inet_pton(AF_INET, "127.0.0.1", &server_addr.sin_addr);

  // connect to any available port
  if (connect(sock, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
    perror("connection failed");
    exit(EXIT_FAILURE);
  }

  // set up the port range to scan
  for (port = 1; port <= PORT_RANGE; port++) {
    // send a SYN packet to the server to open a connection
    send_syn(sock, port);

    // wait for a response (or timeout)
    recv_response(sock, buffer, BUFFER_SIZE);

    // check if the response is a SYN-ACK
    if (buffer[0] == 0x13 && buffer[1] == 0x0B) {
      // found a open port!
      printf("Port %d is open\n", ntohs(server_addr.sin_port));
    }
  }

  // close the socket
  close(sock);

  return 0;
}

// send a SYN packet to the server to open a connection
void send_syn(int sock, int port) {
  struct sockaddr_in client_addr;
  struct sockaddr_in *server_addr = (struct sockaddr_in *)&server_addr;
  char buffer[BUFFER_SIZE];

  client_addr.sin_family = AF_INET;
  client_addr.sin_port = htons(port);
  inet_pton(AF_INET, "127.0.0.1", &client_addr.sin_addr);

  // fill the buffer with the SYN packet
  buffer[0] = 0x11; // SYN packet
  buffer[1] = 0x00;
  buffer[2] = 0x00;
  buffer[3] = 0x00;
  buffer[4] = 0x00;
  buffer[5] = 0x00;
  buffer[6] = 0x00;
  buffer[7] = 0x00;

  // send the SYN packet
  sendto(sock, buffer, 8, 0, (struct sockaddr *)server_addr, sizeof(server_addr));
}

// receive a response (or timeout) from the server
void recv_response(int sock, char *buffer, int size) {
  struct timeval tv;
  fd_set read_fds;
  int ret;

  // set up the timeout
  tv.tv_sec = 2; // 2 seconds
  tv.tv_usec = 0;

  // set up the read set
  FD_ZERO(&read_fds);
  FD_SET(sock, &read_fds);

  // wait for a response or timeout
  ret = select(sock + 1, &read_fds, NULL, NULL, &tv);

  // check if there is a response or timeout
  if (ret == 0) {
    perror("select failed");
    exit(EXIT_FAILURE);
  } else if (ret > 0) {
    // receive the response
    recvfrom(sock, buffer, size, 0, NULL, NULL);
  }
}