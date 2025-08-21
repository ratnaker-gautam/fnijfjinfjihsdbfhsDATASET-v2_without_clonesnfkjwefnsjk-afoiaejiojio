//GEMINI-pro DATASET v1.0 Category: Port Scanner ; Style: energetic
// Blaze through ports like a comet,
// Find those open doors, we'll conquer it!

#include <stdio.h>
#include <stdlib.h>
#include <sys/socket.h>
#include <netinet/in.h>

// Socket jiggery-pokery
int create_socket() {
  int sock = socket(AF_INET, SOCK_STREAM, 0);
  if (sock < 0) {
    perror("Socket creation failed, woe is me!");
    exit(1);
  }
  return sock;
}

// Connect to the target, like a ninja in the night
int connect_to(int sock, const char *ip, int port) {
  struct sockaddr_in addr;
  addr.sin_family = AF_INET;
  addr.sin_addr.s_addr = inet_addr(ip);
  addr.sin_port = htons(port);
  int conn = connect(sock, (struct sockaddr *) &addr, sizeof(addr));
  if (conn < 0) {
    return 0; // Connection failed, better luck next time!
  }
  return 1; // Connection successful, we're like, totally in!
}

int main() {
  printf("Prepare for liftoff, port scanner engaged!\n");
  int sock = create_socket(); // Get our socket ready for some action
  
  // Loop through the target IP and port range, like a boss
  for (int ip = 0; ip < 256; ip++) {
    char ip_str[16];
    sprintf(ip_str, "192.168.1.%d", ip);
    
    for (int port = 1; port < 1024; port++) {
      if (connect_to(sock, ip_str, port)) {
        printf("Port %d on %s is open, we've got 'em!\n", port, ip_str);
      }
    }
  }
  
  printf("Mission complete, ports scanned and conquered!\n");
  close(sock); // We're done, time to close up shop!
  return 0;
}