//GEMINI-pro DATASET v1.0 Category: Wi-Fi Signal Strength Analyzer ; Style: cheerful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <net/if.h>
#include <sys/ioctl.h>
#include <linux/wireless.h>

int main()
{
  // Cheer up! Let's explore the Wi-Fi world together!

  // Get ready for the adventure!
  struct iwreq wrq;
  int sock;

  // Let's say hello to the network interface!
  if ((sock = socket(AF_INET, SOCK_DGRAM, 0)) == -1)
  {
    printf("Ouch! Looks like we can't open a socket. Are you sure you have the right permissions?");
    return -1;
  }

  // Find out which interface we're dealing with
  strcpy(wrq.ifr_name, "wlan0");
  if (ioctl(sock, SIOCGIFNAME, &wrq) == -1)
  {
    printf("Oops! It seems like we can't find the wireless interface. Double-check the name?");
    return -1;
  }

  // Embrace the signal strength!
  if (ioctl(sock, SIOCGIWESSID, &wrq) == -1)
  {
    printf("Darn! Can't retrieve the SSID. Looks like something's not quite right.");
    return -1;
  }

  printf("Drumroll, please! Your SSID is: %s\n", wrq.u.essid.pointer);

  // Let's dig deeper and find out how strong the signal is
  if (ioctl(sock, SIOCGIWSTATS, &wrq) == -1)
  {
    printf("Uh oh, looks like we can't get the signal strength. Time to troubleshoot!");
    return -1;
  }

  // Prepare ourselves for the signal strength (in dBm)
  int quality = wrq.u.qual.qual;
  int level = wrq.u.qual.level;
  int noise = wrq.u.qual.noise;

  // Calculate the signal strength percentage
  int signal_strength = (level - noise) * 100 / 255;

  // Let's show off our results!
  printf("Signal strength, just for you: %d%%\n", signal_strength);

  // Time to wave goodbye!
  close(sock);
  return 0;
}