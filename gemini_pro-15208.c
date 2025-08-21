//GEMINI-pro DATASET v1.0 Category: Port Scanner ; Style: excited
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <netinet/in.h>
#include <sys/socket.h>
#include <arpa/inet.h>

// Get ready for some networking magic!
int main() {
  // Step 1: Become a networking wizard with sockets!
  int socket_descriptor = socket(AF_INET, SOCK_STREAM, 0);
  if (socket_descriptor == -1) {
    // Oops, something went wrong. Maybe try again?
    perror("socket");
    return 1;
  }

  // Step 2: Set up the target for our network adventure!
  struct sockaddr_in target_address;
  memset(&target_address, 0, sizeof(target_address));
  target_address.sin_family = AF_INET; // IPv4, the most common
  target_address.sin_port = htons(80); // Port 80, where the web hangs out
  if (inet_aton("127.0.0.1", &target_address.sin_addr) == 0) {
    // Double-check that IP address!
    perror("inet_aton");
    return 1;
  }

  // Step 3: Knock, knock! Time to connect to our target!
  if (connect(socket_descriptor, (struct sockaddr *)&target_address, sizeof(target_address)) == -1) {
    // Darn, connection failed. Better luck next time!
    perror("connect");
    return 1;
  }

  // Step 4: Yay! We're connected! Let's explore the port!
  char buffer[1024]; // Prepare a buffer for our incoming data
  int bytes_received = recv(socket_descriptor, buffer, sizeof(buffer), 0); // Receive data from the port
  if (bytes_received > 0) {
    // Bingo! We got some juicy data!
    printf("Incoming bytes: %d\n", bytes_received);
    printf("Message from the port: %s\n", buffer); // Unveil the message
  } else if (bytes_received == 0) {
    // The port's closed, but that's okay. We're still explorers!
    printf("Port closed.\n");
  } else {
    // Uh-oh, something went wrong. Let's try again later!
    perror("recv");
  }

  // Step 5: Time to say goodbye and close our connection gracefully
  close(socket_descriptor);
  return 0;
}