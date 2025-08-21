//GPT-4o-mini DATASET v1.0 Category: Firewall ; Style: accurate
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <netinet/ip.h>
#include <netinet/ip_icmp.h>
#include <sys/socket.h>
#include <sys/types.h>
#include <unistd.h>
#include <errno.h>

// Function to calculate the checksum
unsigned short checksum(void *b, int len) {    
    unsigned short *buf = b;
    unsigned int sum = 0;
    unsigned short result;

    for (sum = 0; len > 1; len -= 2) {
        sum += *buf++;
    }
    if (len == 1) {
        sum += *(unsigned char *)buf;
    }
    sum = (sum >> 16) + (sum & 0xFFFF);
    sum += (sum >> 16);
    result = ~sum;
    return result;
}

// Function to create and send ICMP echo request
void send_icmp_request(const char *target_ip) {
    int sockfd;
    struct sockaddr_in addr;
    struct icmp icmp_packet;

    sockfd = socket(AF_INET, SOCK_RAW, IPPROTO_ICMP);
    if (sockfd < 0) {
        perror("Socket creation failed");
        exit(EXIT_FAILURE);
    }

    memset(&addr, 0, sizeof(addr));
    addr.sin_family = AF_INET;
    addr.sin_addr.s_addr = inet_addr(target_ip);

    memset(&icmp_packet, 0, sizeof(icmp_packet));
    icmp_packet.icmp_type = ICMP_ECHO;
    icmp_packet.icmp_code = 0;
    icmp_packet.icmp_seq = htons(1);
    icmp_packet.icmp_id = getpid();
    icmp_packet.icmp_cksum = checksum(&icmp_packet, sizeof(icmp_packet));

    if (sendto(sockfd, &icmp_packet, sizeof(icmp_packet), 0, (struct sockaddr*)&addr, sizeof(addr)) <= 0) {
        perror("Sendto failed");
        exit(EXIT_FAILURE);
    }

    printf("ICMP Echo Request sent to %s\n", target_ip);
    close(sockfd);
}

// Function to set firewall rules
void set_firewall_rules() {
    system("iptables -A INPUT -p icmp --icmp-type echo-request -j ACCEPT");
    system("iptables -A INPUT -p icmp --icmp-type echo-reply -j ACCEPT");
    system("iptables -A INPUT -p icmp -j DROP");
}

// Function to print the current firewall rules
void print_firewall_rules() {
    printf("Current Firewall Rules:\n");
    system("iptables -L -n -v");
}

// Main function
int main(int argc, char *argv[]) {
    if (argc != 2) {
        fprintf(stderr, "Usage: %s <target_ip>\n", argv[0]);
        exit(EXIT_FAILURE);
    }

    const char *target_ip = argv[1];
    printf("Setting up firewall...\n");
    set_firewall_rules();
    print_firewall_rules();

    send_icmp_request(target_ip);
    return 0;
}