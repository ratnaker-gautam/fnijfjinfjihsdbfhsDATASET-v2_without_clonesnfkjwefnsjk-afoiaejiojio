//LLAMA2-13B DATASET v1.0 Category: Port Scanner ; Style: distributed
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define PORT_RANGE 10000-20000
#define MAX_SLAVES 10

int main(int argc, char *argv[]) {
  int master_fd, slave_fds[MAX_SLAVES];
  struct sockaddr_in master_addr, slave_addrs[MAX_SLAVES];
  socklen_t address_len = sizeof(struct sockaddr_in);
  int i, j;

  // Create the master socket
  if ((master_fd = socket(AF_INET, SOCK_STREAM, 0)) == 0) {
    perror("Master socket creation failed");
    exit(EXIT_FAILURE);
  }

  // Set up the master address
  memset(&master_addr, 0, sizeof(struct sockaddr_in));
  master_addr.sin_family = AF_INET;
  master_addr.sin_addr.s_addr = INADDR_ANY;
  master_addr.sin_port = htons(10000); // Listen on port 10000

  // Bind the master socket
  if (bind(master_fd, (struct sockaddr *)&master_addr, sizeof(master_addr)) < 0) {
    perror("Master socket binding failed");
    exit(EXIT_FAILURE);
  }

  // Set up the slave sockets
  for (i = 0; i < MAX_SLAVES; i++) {
    slave_fds[i] = socket(AF_INET, SOCK_STREAM, 0);
    if (slave_fds[i] == 0) {
      perror("Slave socket creation failed");
      exit(EXIT_FAILURE);
    }

    // Set up the slave addresses
    memset(&slave_addrs[i], 0, sizeof(struct sockaddr_in));
    slave_addrs[i].sin_family = AF_INET;
    slave_addrs[i].sin_addr.s_addr = INADDR_ANY;
    slave_addrs[i].sin_port = htons(10000 + i * 100); // Listen on port 10000 + i * 100

    // Bind the slave sockets
    if (bind(slave_fds[i], (struct sockaddr *)&slave_addrs[i], sizeof(slave_addrs[i])) < 0) {
      perror("Slave socket binding failed");
      exit(EXIT_FAILURE);
    }
  }

  // Start the master socket
  if (listen(master_fd, MAX_SLAVES) < 0) {
    perror("Master socket listening failed");
    exit(EXIT_FAILURE);
  }

  // Start the slave sockets
  for (i = 0; i < MAX_SLAVES; i++) {
    if (listen(slave_fds[i], 1) < 0) {
      perror("Slave socket listening failed");
      exit(EXIT_FAILURE);
    }
  }

  // Accept connections on the master socket
  while (1) {
    int client_fd = accept(master_fd, NULL, NULL);
    if (client_fd < 0) {
      perror("Master socket accept failed");
      exit(EXIT_FAILURE);
    }

    // Distribute the client connection to a slave socket
    for (i = 0; i < MAX_SLAVES; i++) {
      if (slave_fds[i] > 0) {
        break;
      }
    }

    if (i == MAX_SLAVES) {
      // All slave sockets are busy, close the client connection
      close(client_fd);
      continue;
    }

    // Connect the client to the slave socket
    if (connect(slave_fds[i], NULL, NULL) < 0) {
      perror("Slave socket connect failed");
      exit(EXIT_FAILURE);
    }

    // Start the slave socket
    if (listen(slave_fds[i], 1) < 0) {
      perror("Slave socket listening failed");
      exit(EXIT_FAILURE);
    }

    // Accept connections on the slave socket
    while (1) {
      int client_fd2 = accept(slave_fds[i], NULL, NULL);
      if (client_fd2 < 0) {
        perror("Slave socket accept failed");
        exit(EXIT_FAILURE);
      }

      // Scan the client's port
      struct sockaddr_in client_addr;
      socklen_t client_len = sizeof(client_addr);
      if (getpeername(client_fd2, (struct sockaddr *)&client_addr, &client_len) < 0) {
        perror("Slave socket getpeername failed");
        exit(EXIT_FAILURE);
      }

      printf("Client IP: %s, Port: %d\n", inet_ntoa(client_addr.sin_addr), ntohs(client_addr.sin_port));

      // Close the client connection
      close(client_fd2);
    }
  }

  // Close the slave sockets
  for (i = 0; i < MAX_SLAVES; i++) {
    close(slave_fds[i]);
  }

  // Close the master socket
  close(master_fd);

  return 0;
}