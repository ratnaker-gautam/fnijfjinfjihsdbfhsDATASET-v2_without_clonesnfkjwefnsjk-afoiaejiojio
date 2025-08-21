//Code Llama-13B DATASET v1.0 Category: Intrusion detection system ; Style: calm
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_IPS 100
#define MAX_THREATS 10

typedef struct {
  char ip[16];
  int num_threats;
  char threats[MAX_THREATS][16];
} ip_info;

ip_info ips[MAX_IPS];
int num_ips = 0;

void add_ip(char* ip) {
  strcpy(ips[num_ips].ip, ip);
  ips[num_ips].num_threats = 0;
  num_ips++;
}

void add_threat(char* ip, char* threat) {
  for (int i = 0; i < num_ips; i++) {
    if (strcmp(ips[i].ip, ip) == 0) {
      strcpy(ips[i].threats[ips[i].num_threats], threat);
      ips[i].num_threats++;
      break;
    }
  }
}

void print_ips() {
  for (int i = 0; i < num_ips; i++) {
    printf("%s:", ips[i].ip);
    for (int j = 0; j < ips[i].num_threats; j++) {
      printf(" %s", ips[i].threats[j]);
    }
    printf("\n");
  }
}

int main() {
  add_ip("192.168.1.1");
  add_ip("192.168.1.2");
  add_ip("192.168.1.3");

  add_threat("192.168.1.1", "malware");
  add_threat("192.168.1.1", "ransomware");
  add_threat("192.168.1.2", "phishing");
  add_threat("192.168.1.3", "botnet");

  print_ips();

  return 0;
}