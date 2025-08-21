//Code Llama-13B DATASET v1.0 Category: Subnet Calculator ; Style: Dennis Ritchie
/*
 * subnet.c
 * A subnet calculator program
 */

#include <stdio.h>

int main(int argc, char *argv[]) {
    if (argc < 2) {
        printf("Usage: %s <ip address>\n", argv[0]);
        return 1;
    }

    char *ip = argv[1];
    char *mask = argv[2];

    if (mask == NULL) {
        mask = "255.255.255.0";
    }

    int ip_int = ip_to_int(ip);
    int mask_int = ip_to_int(mask);

    int subnet_int = ip_int & mask_int;

    char subnet[16];
    int_to_ip(subnet_int, subnet);

    printf("Subnet: %s\n", subnet);

    return 0;
}

int ip_to_int(char *ip) {
    int ip_int = 0;
    char *ptr = ip;

    while (*ptr != '\0') {
        ip_int = ip_int * 256 + *ptr - '0';
        ptr++;
    }

    return ip_int;
}

void int_to_ip(int ip_int, char *ip) {
    char *ptr = ip;

    for (int i = 3; i >= 0; i--) {
        *ptr = (ip_int >> (i * 8)) & 0xFF;
        ptr++;
    }

    *ptr = '\0';
}