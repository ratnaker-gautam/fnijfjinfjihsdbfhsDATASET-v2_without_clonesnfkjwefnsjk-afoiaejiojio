//GEMINI-pro DATASET v1.0 Category: Wireless Network Scanner ; Style: minimalist
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <errno.h>

#include <sys/types.h>
#include <sys/socket.h>
#include <arpa/inet.h>
#include <netdb.h>

#define DEFAULT_PORT 8021
#define DEFAULT_BROADCAST_IP "192.168.1.255"
#define MAX_BUF_SIZE 4096

// Function to send a probe request to a specific IP address
int send_probe_request(char *ip_addr) {
  int sockfd, err;
  struct sockaddr_in broadcast_addr;

  // Create a UDP socket
  sockfd = socket(AF_INET, SOCK_DGRAM, 0);
  if (sockfd < 0) {
    perror("Could not create socket");
    return -1;
  }

  // Set the broadcast option on the socket
  err = setsockopt(sockfd, SOL_SOCKET, SO_BROADCAST, &err, sizeof(err));
  if (err < 0) {
    perror("Could not set broadcast option");
    close(sockfd);
    return -1;
  }

  // Set the broadcast address
  memset(&broadcast_addr, 0, sizeof(broadcast_addr));
  broadcast_addr.sin_family = AF_INET;
  broadcast_addr.sin_port = htons(DEFAULT_PORT);
  broadcast_addr.sin_addr.s_addr = inet_addr(ip_addr);

  // Create a probe request message
  char probe_request[MAX_BUF_SIZE];
  memset(probe_request, 0, sizeof(probe_request));
  sprintf(probe_request, "Probe Request");

  // Send the probe request
  err = sendto(sockfd, probe_request, strlen(probe_request),
              0, (const struct sockaddr *)&broadcast_addr,
              sizeof(broadcast_addr));
  if (err < 0) {
    perror("Could not send probe request");
    close(sockfd);
    return -1;
  }

  close(sockfd);
  return 0;
}

// Function to receive probe responses from wireless devices
int receive_probe_responses(char *ip_addr) {
  int sockfd, err, n;
  struct sockaddr_in local_addr;
  char buf[MAX_BUF_SIZE];

  // Create a UDP socket
  sockfd = socket(AF_INET, SOCK_DGRAM, 0);
  if (sockfd < 0) {
    perror("Could not create socket");
    return -1;
  }

  // Set the local address
  memset(&local_addr, 0, sizeof(local_addr));
  local_addr.sin_family = AF_INET;
  local_addr.sin_port = htons(DEFAULT_PORT);
  local_addr.sin_addr.s_addr = inet_addr(ip_addr);

  // Bind the socket to the local address
  err = bind(sockfd, (const struct sockaddr *)&local_addr, sizeof(local_addr));
  if (err < 0) {
    perror("Could not bind socket");
    close(sockfd);
    return -1;
  }

  // Receive probe responses
  while (1) {
    n = recvfrom(sockfd, buf, sizeof(buf), 0, NULL, NULL);
    if (n < 0) {
      perror("Could not receive probe response");
      close(sockfd);
      return -1;
    }

    // Process the probe response
    printf("%s\n", buf);
  }

  close(sockfd);
  return 0;
}

// Main function
int main(int argc, char *argv[]) {
  char *ip_addr;

  // Check if an IP address was specified
  if (argc < 2) {
    ip_addr = DEFAULT_BROADCAST_IP;
  } else {
    ip_addr = argv[1];
  }

  // Send a probe request
  send_probe_request(ip_addr);

  // Receive probe responses
  receive_probe_responses(ip_addr);

  return 0;
}