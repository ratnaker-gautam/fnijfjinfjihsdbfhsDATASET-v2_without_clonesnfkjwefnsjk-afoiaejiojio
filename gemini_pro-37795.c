//GEMINI-pro DATASET v1.0 Category: Subnet Calculator ; Style: Ken Thompson
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <arpa/inet.h>
#include <netdb.h>

#define MAX_IP_LENGTH 16
#define MAX_MASK_LENGTH 8

typedef struct {
    unsigned int ip;
    unsigned int mask;
} ip_mask_t;

int get_ip_mask(char *ip_str, char *mask_str, ip_mask_t *ip_mask) {
    struct sockaddr_in sa;
    unsigned int mask;

    if (inet_pton(AF_INET, ip_str, &sa) != 1) {
        return -1;
    }
    ip_mask->ip = sa.sin_addr.s_addr;

    if (mask_str == NULL) {
        mask = 0xFFFFFFFF;
    } else if (inet_pton(AF_INET, mask_str, &sa) != 1) {
        return -1;
    } else {
        mask = sa.sin_addr.s_addr;
    }
    ip_mask->mask = mask;

    return 0;
}

void print_ip_mask(ip_mask_t *ip_mask) {
    char ip_str[MAX_IP_LENGTH];
    char mask_str[MAX_MASK_LENGTH];

    inet_ntop(AF_INET, &ip_mask->ip, ip_str, MAX_IP_LENGTH);
    inet_ntop(AF_INET, &ip_mask->mask, mask_str, MAX_MASK_LENGTH);

    printf("IP: %s\n", ip_str);
    printf("Mask: %s\n", mask_str);
}

int main(int argc, char **argv) {
    ip_mask_t ip_mask;
    int ret;

    if (argc != 3) {
        fprintf(stderr, "Usage: %s <ip> <mask>\n", argv[0]);
        return 1;
    }

    ret = get_ip_mask(argv[1], argv[2], &ip_mask);
    if (ret != 0) {
        fprintf(stderr, "Invalid IP or mask\n");
        return 1;
    }

    print_ip_mask(&ip_mask);

    return 0;
}