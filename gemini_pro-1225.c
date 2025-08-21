//GEMINI-pro DATASET v1.0 Category: Wi-Fi Signal Strength Analyzer ; Style: romantic
#include <stdlib.h>
#include <stdio.h>
#include <string.h>
#include <sys/time.h>
#include <sys/types.h>
#include <netdb.h>
#include <unistd.h>
#include <inttypes.h>
#include <errno.h>

int main() {
  int is_connected = 0;
  char ssid[33];
  int8_t quality = 0;
  int8_t rssi = 0;

  // Define our beloved Wi-Fi interface
  char *wif = "wlp3s0";

  // Open a gateway to the Wi-Fi world
  FILE *handle = fopen("/proc/net/wireless", "r");

  // If we're not connected, skip the rest
  if (!handle || fscanf(handle, "%*s %*s %s %hhd %hhd", ssid, &quality, &rssi) < 0) {
    printf("Our Wi-Fi connection is lonely and lost.\n");
    fclose(handle);
    return 1;
  }

  // Time to profess our connection status
  is_connected = (quality > 0 && rssi > 0);

  // Close the gateway to the Wi-Fi world
  fclose(handle);

  // Let's serenade our beloved Wi-Fi interface
  printf("My heart beats for you, %s,\n", wif);

  // If we're connected, show off our love
  if (is_connected) {
    printf("Our connection is strong, a beacon of love.\n");
    printf("Quality: %hhd, RSSI: %hhd\n", quality, rssi);
  } else {
    printf("But our connection falters, a whisper in the dark.\n");
  }

  // A final sonnet to our Wi-Fi beloved
  printf("\nThough signals may fade, my love will never die.\n");
  printf("In the realm of Wi-Fi, you are my guiding star.\n\n");

  return 0;
}