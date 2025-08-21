//GEMINI-pro DATASET v1.0 Category: Wi-Fi Signal Strength Analyzer ; Style: lively
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <string.h>
#include <sys/socket.h>
#include <net/if.h>
#include <linux/wireless.h>
#include <netdb.h>

// A lively take on Wi-Fi Signal Strength Analyzer
// Prepare to embark on a captivating signal-detecting adventure!

// Our trusty signal-sniffing hound
int main() {
  // Let's get this show on the road!
  printf("\nPrepare for Wi-Fi Signal Strength Supremacy!!\n");

  // Socket, the gateway to our network exploration
  int sock = socket(AF_INET, SOCK_DGRAM, 0);
  if (sock < 0) {
    printf("Socket creation: Mission failed. Abort!\n");
    return -1;
  }

  // Interface, the bridge to our Wi-Fi realm
  struct ifreq ifr;
  strncpy(ifr.ifr_name, "wlan0", IFNAMSIZ);

  // Requesting our signal status, loud and clear!
  if (ioctl(sock, SIOCGIWESSID, &ifr) < 0) {
    printf("Couldn't retrieve SSID. Signal lost!\n");
    return -1;
  }

  // Parsing our signal, one delicious decibel at a time
  struct iwreq req;
  strncpy(req.ifr_name, "wlan0", IFNAMSIZ);
  if (ioctl(sock, SIOCGIWSTATS, &req) < 0) {
    printf("Signal strength retrieval: Mission impossible!\n");
    return -1;
  }

  // Presenting our signal strength, like a badge of honor
  printf("\nWi-Fi Signal Strength: %d dBm\n", req.u.qual.qual);

  // Our signal strength, a riveting saga!
  if (req.u.qual.qual >= -60) {
    printf("Signal: as strong as Hercules, conquering the airwaves!\n");
  } else if (req.u.qual.qual < -60 && req.u.qual.qual >= -70) {
    printf("Signal: a valiant warrior, fighting through interference!\n");
  } else if (req.u.qual.qual < -70 && req.u.qual.qual >= -80) {
    printf("Signal: a flickering flame, holding on with a thread!\n");
  } else {
    printf("Signal: lost in the digital abyss, like a ghost in the night!\n");
  }

  // Farewell, our signal-seeking expedition concludes
  printf("\nUntil next time, may your signals be strong and your internet fast!\n");

  // Tidy up, like a responsible code citizen
  close(sock);
  return 0;
}