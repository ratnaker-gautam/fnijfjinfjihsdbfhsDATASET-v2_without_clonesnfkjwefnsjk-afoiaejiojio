//GEMINI-pro DATASET v1.0 Category: Port Scanner ; Style: creative
// Welcome, traveler! This humble abode is a port scanner, a tool to peek into the bustling network's secret passages.

#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <errno.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>

// Our trusty mount, a socket file descriptor
int sockfd;

// This function sets up our socket, where the network magic happens
int init_socket() {
  // We summon a socket, a portal to the digital wilderness
  sockfd = socket(AF_INET, SOCK_STREAM, 0);
  
  // Did our socket conjuration fail? Alas!
  if (sockfd < 0) {
    perror("Socket creation failed");
    exit(EXIT_FAILURE);
  }

  return sockfd;
}

// This function lets us connect to a specific port on a given IP address
int connect_to_port(char *ip, int port) {
  struct sockaddr_in server_addr;

  // We create the server's address, the destination of our connection
  server_addr.sin_family = AF_INET;
  server_addr.sin_port = htons(port);
  server_addr.sin_addr.s_addr = inet_addr(ip);

  // Now, we attempt to establish a connection with the server
  int status = connect(sockfd, (struct sockaddr *)&server_addr, sizeof(server_addr));
  
  // Did our connection attempt succeed? Huzzah!
  if (status == 0) {
    return 0;
  }
  
  // Alas, our connection attempt failed.
  return -1;
}

// The main event! We scan a range of ports and reveal their secrets
int main() {
  char *ip = "127.0.0.1"; // The IP address we wish to explore
  int start_port = 1; // The starting port of our journey
  int end_port = 1024; // The final port we shall reach

  // We summon the socket, our trusty steed
  init_socket();

  printf("Scanning ports %d to %d on %s...\n", start_port, end_port, ip);

  // Let us explore each port, one by one
  for (int port = start_port; port <= end_port; port++) {
    int status = connect_to_port(ip, port);
    
    // If the connection succeeded, we've found a secret passage!
    if (status == 0) {
      printf("Port %d is open!\n", port);
    }  
  }

  // Our journey ends here. We close the socket, our portal to the network's secrets.
  close(sockfd);

  return 0;
}