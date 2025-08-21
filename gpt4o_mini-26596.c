//GPT-4o-mini DATASET v1.0 Category: Firewall ; Style: modular
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_IPS 100
#define IP_LENGTH 16

typedef struct {
    char allowedIPs[MAX_IPS][IP_LENGTH];
    int allowedCount;
    char deniedIPs[MAX_IPS][IP_LENGTH];
    int deniedCount;
} Firewall;

// Function prototypes
void initializeFirewall(Firewall *fw);
void addAllowedIP(Firewall *fw, const char *ip);
void addDeniedIP(Firewall *fw, const char *ip);
int isIPAllowed(Firewall *fw, const char *ip);
int isIPDenied(Firewall *fw, const char *ip);
void displayFirewallRules(Firewall *fw);

int main() {
    Firewall fw;
    initializeFirewall(&fw);

    // Example data
    addAllowedIP(&fw, "192.168.1.5");
    addAllowedIP(&fw, "192.168.1.10");
    addDeniedIP(&fw, "192.168.1.100");

    displayFirewallRules(&fw);

    // Simulated incoming connection
    char testIP[IP_LENGTH];
    printf("\nEnter the IP to check access: ");
    scanf("%s", testIP);

    if (isIPDenied(&fw, testIP)) {
        printf("Access denied for IP: %s\n", testIP);
    } else if (isIPAllowed(&fw, testIP)) {
        printf("Access granted for IP: %s\n", testIP);
    } else {
        printf("IP: %s is not explicitly allowed or denied.\n", testIP);
    }

    return 0;
}

void initializeFirewall(Firewall *fw) {
    fw->allowedCount = 0;
    fw->deniedCount = 0;
}

void addAllowedIP(Firewall *fw, const char *ip) {
    if (fw->allowedCount < MAX_IPS) {
        strncpy(fw->allowedIPs[fw->allowedCount], ip, IP_LENGTH);
        fw->allowedCount++;
    } else {
        printf("Maximum allowed IPs reached!\n");
    }
}

void addDeniedIP(Firewall *fw, const char *ip) {
    if (fw->deniedCount < MAX_IPS) {
        strncpy(fw->deniedIPs[fw->deniedCount], ip, IP_LENGTH);
        fw->deniedCount++;
    } else {
        printf("Maximum denied IPs reached!\n");
    }
}

int isIPAllowed(Firewall *fw, const char *ip) {
    for (int i = 0; i < fw->allowedCount; i++) {
        if (strcmp(fw->allowedIPs[i], ip) == 0) {
            return 1; // IP is allowed
        }
    }
    return 0; // IP is not allowed
}

int isIPDenied(Firewall *fw, const char *ip) {
    for (int i = 0; i < fw->deniedCount; i++) {
        if (strcmp(fw->deniedIPs[i], ip) == 0) {
            return 1; // IP is denied
        }
    }
    return 0; // IP is not denied
}

void displayFirewallRules(Firewall *fw) {
    printf("\nAllowed IPs:\n");
    for (int i = 0; i < fw->allowedCount; i++) {
        printf(" - %s\n", fw->allowedIPs[i]);
    }

    printf("\nDenied IPs:\n");
    for (int i = 0; i < fw->deniedCount; i++) {
        printf(" - %s\n", fw->deniedIPs[i]);
    }
}