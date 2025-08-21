//Code Llama-13B DATASET v1.0 Category: Firewall ; Style: Romeo and Juliet
/*
 * A Firewall program in the style of Romeo and Juliet
 *
 * Written by @cprogrammer123
 *
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_IPS 1000

typedef struct {
  char ip[16];
  int count;
} IpCount;

int main(void) {
  IpCount ips[MAX_IPS];
  int i, j;
  char line[128];
  char ip[16];
  int count;

  // Initialize the array of IPs
  for (i = 0; i < MAX_IPS; i++) {
    ips[i].count = 0;
  }

  // Read the input file
  FILE *fp = fopen("input.txt", "r");
  while (fgets(line, 128, fp)) {
    sscanf(line, "%s %d", ip, &count);
    for (i = 0; i < MAX_IPS; i++) {
      if (strcmp(ip, ips[i].ip) == 0) {
        ips[i].count += count;
        break;
      }
    }
    if (i == MAX_IPS) {
      printf("Error: Too many IPs\n");
      return 1;
    }
  }
  fclose(fp);

  // Print the results
  for (i = 0; i < MAX_IPS; i++) {
    if (ips[i].count > 0) {
      printf("%s: %d\n", ips[i].ip, ips[i].count);
    }
  }

  return 0;
}