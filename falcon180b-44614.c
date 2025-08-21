//Falcon-180B DATASET v1.0 Category: Intrusion detection system ; Style: modular
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_LINE_LENGTH 1024
#define MAX_ALLOWED_ATTEMPTS 3
#define MAX_BLOCKED_IPS 10

typedef struct {
    char ip[16];
    int attempts;
} BlockedIP;

BlockedIP blockedIps[MAX_BLOCKED_IPS];
int numBlockedIps = 0;

void addBlockedIp(char* ip) {
    strcpy(blockedIps[numBlockedIps].ip, ip);
    blockedIps[numBlockedIps].attempts = 0;
    numBlockedIps++;
}

int isIpBlocked(char* ip) {
    int i;
    for (i = 0; i < numBlockedIps; i++) {
        if (strcmp(blockedIps[i].ip, ip) == 0) {
            return 1;
        }
    }
    return 0;
}

void blockIp(char* ip) {
    int i;
    for (i = 0; i < numBlockedIps; i++) {
        if (strcmp(blockedIps[i].ip, ip) == 0) {
            blockedIps[i].attempts++;
            if (blockedIps[i].attempts >= MAX_ALLOWED_ATTEMPTS) {
                printf("IP %s has been blocked due to too many failed login attempts.\n", ip);
            }
            return;
        }
    }
    addBlockedIp(ip);
    printf("IP %s has been blocked due to too many failed login attempts.\n", ip);
}

int main() {
    char line[MAX_LINE_LENGTH];
    char ip[16];
    int attempts = 0;

    while (fgets(line, MAX_LINE_LENGTH, stdin)!= NULL) {
        if (sscanf(line, "Login attempt from IP: %15s", ip) == 1) {
            attempts = 0;
            while (fgets(line, MAX_LINE_LENGTH, stdin)!= NULL) {
                if (sscanf(line, "Failed login attempt from IP: %15s", ip) == 1) {
                    attempts++;
                    if (attempts >= MAX_ALLOWED_ATTEMPTS) {
                        blockIp(ip);
                    }
                    break;
                }
            }
        }
    }

    return 0;
}