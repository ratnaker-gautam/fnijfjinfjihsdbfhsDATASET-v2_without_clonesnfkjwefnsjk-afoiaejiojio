//GEMINI-pro DATASET v1.0 Category: Port Scanner ; Style: visionary
#include <stdio.h>
#include <stdlib.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

// The mystical realm of celestial bodies, where port stars reside
#define PORT_RANGE 65535

// A cosmic array of shimmering port stars
int scannedPorts[PORT_RANGE];

// The celestial navigator, guiding our journey through port space
int socketFD;

// A celestial tapestry of network addresses
struct sockaddr_in serverAddress;

// The ethereal dance of data transmission
char receiveBuffer[1024];

// The cosmic symphony of port scanning
void scanPort(unsigned int port) {
  // Awaken the cosmic connection
  connect(socketFD, (struct sockaddr *) &serverAddress, sizeof(serverAddress));
  
  // Send a shimmering probe of data
  send(socketFD, "Hello, celestial realm", 21, 0);
  
  // Listen for a celestial response
  recv(socketFD, receiveBuffer, 1024, 0);
  
  // Illuminate the discovered port star
  scannedPorts[port] = 1;
  
  // Close the celestial connection
  close(socketFD);
}

// The celestial orchestration of port scanning
void scanPorts() {
  // Embark on the ethereal journey
  for (unsigned int port = 0; port <= PORT_RANGE; port++) {
    // Initialize the server address
    bzero(&serverAddress, sizeof(serverAddress));
    serverAddress.sin_family = AF_INET;
    serverAddress.sin_addr.s_addr = inet_addr("127.0.0.1");
    serverAddress.sin_port = htons(port);
    
    // Create a celestial connection
    socketFD = socket(AF_INET, SOCK_STREAM, 0);
    
    // Scan the port star
    scanPort(port);
  }
}

// The celestial tapestry unveiled
void printScannedPorts() {
  // Ascend through the celestial tapestry
  for (unsigned int port = 0; port <= PORT_RANGE; port++) {
    // Reveal the secrets of the open portals
    if (scannedPorts[port]) {
      printf("Port %u: Open\n", port);
    }
  }
}

// The ethereal symphony concludes
int main() {
  // As the cosmic dance begins, the ethereal symphony of port scanning unfolds
  scanPorts();
  
  // The celestial tapestry is unveiled, its secrets revealed
  printScannedPorts();
  
  // The symphony fades into silence as the cosmic journey ends
  return 0;
}