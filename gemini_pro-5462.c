//GEMINI-pro DATASET v1.0 Category: Network Ping Test ; Style: relaxed
// Hey there, ping me if you're out there!

#include <stdio.h>
#include <stdlib.h>
#include <arpa/inet.h> // For my IP pinging needs
#include <sys/time.h> // Time to respond, please
#include <sys/socket.h> // Socket power!

// This is just a placeholder, feel free to change it to your target
#define TARGET_IP "127.0.0.1"
#define PORT 8080 // Let's use port 8080 for our ping-pong

// Let's keep track of our journey
#define MAX_TTL 32 // 32 hops is the max we'll allow

// ICMP, the protocol we'll be using
#define ICMP_HEADER_LENGTH 8 // 8 bytes for the ICMP header

// ICMP types and codes
#define ICMP_ECHO_REQUEST 8
#define ICMP_ECHO_REPLY 0

// Socket, we need a socket to chat
int sock;

// Our trusty packet
unsigned char packet[256];

// Ping intervals, 1 second apart feels good
#define INTERVAL_USEC 1000000 // 1 million microseconds

// Timestamps for our round-trip time
struct timeval start, end;

int main() {
  // Creating our socket, ICMP is our protocol of choice
  sock = socket(AF_INET, SOCK_RAW, IPPROTO_ICMP);
  if (sock < 0) {
    printf("Socket creation failed. Are you root? :( \n");
    return -1;
  }

  // Time to set up our target's IP
  struct sockaddr_in dest_addr;
  dest_addr.sin_family = AF_INET;
  dest_addr.sin_port = htons(PORT);
  inet_pton(AF_INET, TARGET_IP, &(dest_addr.sin_addr));

  // Let's cook up our ICMP packet
  packet[0] = ICMP_ECHO_REQUEST; // We're pinging, remember?
  packet[1] = 0; // Code, 0 for echo requests
  packet[2] = 0; // Checksum, we'll set this later
  packet[3] = 0; // Rest of the header, not important right now

  // Time to ping with different TTLs
  for (int ttl = 1; ttl <= MAX_TTL; ttl++) {

    // Set the TTL
    if (setsockopt(sock, IPPROTO_IP, IP_TTL, &ttl, sizeof(ttl)) < 0) {
      printf("Setting TTL failed. Hope you're not behind a firewall? :P \n");
      close(sock);
      return -1;
    }

    // Send our packet, let's see if we get a reply
    if (sendto(sock, packet, ICMP_HEADER_LENGTH, 0, (struct sockaddr *)&dest_addr, sizeof(dest_addr)) < 0) {
      printf("Packet send failed. Maybe the target is down? :S \n");
      close(sock);
      return -1;
    }

    // Now, let's wait for a response
    socklen_t addr_len = sizeof(dest_addr);
    if (recvfrom(sock, packet, sizeof(packet), 0, (struct sockaddr *)&dest_addr, &addr_len) < 0) {
      printf("No response received. Target might not be reachable. :(\n");
    } else {
      // Calculate our round-trip time
      gettimeofday(&end, NULL);
      long rtt = (end.tv_sec - start.tv_sec) * 1000000 + (end.tv_usec - start.tv_usec);
      printf("Reached %s in %ld microseconds with a TTL of %d\n", TARGET_IP, rtt, ttl);
      printf("That's %ld milliseconds. Not too shabby! :) \n", rtt / 1000);

      // If it's an ICMP reply, let's make sure it's what we're looking for
      if (packet[ICMP_HEADER_LENGTH] == ICMP_ECHO_REPLY) {
        printf("Yay! We got a proper ICMP reply from %s \n", TARGET_IP);
      } else {
        printf("Hmm, we got something, but it's not an ICMP echo reply. Weird. :/ \n");
      }
    }

    // Let's not spam, wait a bit before the next ping
    usleep(INTERVAL_USEC);
  }

  // Time to say goodbye, close our socket
  close(sock);
  printf("All done! Hope you enjoyed the ping-pong. :) \n");
  return 0;
}