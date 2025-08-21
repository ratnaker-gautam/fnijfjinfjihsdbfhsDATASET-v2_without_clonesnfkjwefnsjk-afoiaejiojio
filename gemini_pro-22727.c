//GEMINI-pro DATASET v1.0 Category: Port Scanner ; Style: post-apocalyptic
// Welcome to the Wasteland, scavenger! This port scanner will help you find treasures and avoid traps.

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

typedef struct {
  int port;
  const char *description;
} Port;

Port ports[] = {
  { 21, "FTP" },
  { 22, "SSH" },
  { 25, "SMTP" },
  { 80, "HTTP" },
  { 443, "HTTPS" },
  { 139, "NetBIOS" },
  { 445, "SMB" },
  { 3389, "RDP" },
  { 5900, "VNC" },
  { 8080, "Apache Tomcat" }
};

int main(int argc, char *argv[]) {
  if (argc < 2) {
    printf("Usage: %s <target IP address>\n", argv[0]);
    return EXIT_FAILURE;
  }

  char *target = argv[1];
  int sockfd;
  struct sockaddr_in servaddr;

  // Craft a socket to send our probes through
  sockfd = socket(AF_INET, SOCK_STREAM, 0);
  if (sockfd < 0) {
    perror("socket");
    return EXIT_FAILURE;
  }

  // Set up the target address
  memset(&servaddr, 0, sizeof(servaddr));
  servaddr.sin_family = AF_INET;
  servaddr.sin_port = htons(0); // Let the OS assign us a port
  if (inet_pton(AF_INET, target, &servaddr.sin_addr) <= 0) {
    perror("inet_pton");
    return EXIT_FAILURE;
  }

  // Begin the scan
  printf("Scanning %s...\n", target);
  for (int i = 0; i < sizeof(ports) / sizeof(Port); i++) {
    // Set the target port
    servaddr.sin_port = htons(ports[i].port);

    // Attempt to connect
    if (connect(sockfd, (struct sockaddr *)&servaddr, sizeof(servaddr)) == 0) {
      printf("Port %d (%s) is open!\n", ports[i].port, ports[i].description);
    }
  }

  // Cleanup
  close(sockfd);

  return EXIT_SUCCESS;
}