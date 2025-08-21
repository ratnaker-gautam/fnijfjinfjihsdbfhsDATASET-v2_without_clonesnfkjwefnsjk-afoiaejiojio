//GPT-4o-mini DATASET v1.0 Category: Firewall ; Style: portable
#include <stdio.h>
#include <stdlib.h>
#include <pcap.h>
#include <netinet/ip.h>
#include <netinet/udp.h>
#include <netinet/tcp.h>
#include <arpa/inet.h>
#include <string.h>

#define MAX_RULES 100
#define ETH_HLEN 14

typedef struct {
    char protocol[10];
    unsigned short port;
    int allow; // 1 for allow, 0 for block
} FirewallRule;

FirewallRule rules[MAX_RULES];
int rule_count = 0;

void add_rule(const char *protocol, unsigned short port, int allow) {
    if (rule_count < MAX_RULES) {
        strncpy(rules[rule_count].protocol, protocol, 10);
        rules[rule_count].port = port;
        rules[rule_count].allow = allow;
        rule_count++;
    } else {
        printf("Maximum rule limit reached!\n");
    }
}

int should_allow_packet(const struct ip *ip_header, int protocol, unsigned short port) {
    for (int i = 0; i < rule_count; i++) {
        if (strcmp(rules[i].protocol, (protocol == IPPROTO_TCP) ? "TCP" : "UDP") == 0 &&
            rules[i].port == port) {
            return rules[i].allow;
        }
    }
    // Default allow
    return 1;
}

void packet_handler(u_char *args, const struct pcap_pkthdr *header, const u_char *packet) {
    struct ip *ip_header = (struct ip *)(packet + ETH_HLEN);
    unsigned short port = 0;

    if (ip_header->ip_p == IPPROTO_TCP) {
        struct tcphdr *tcp_header = (struct tcphdr *)(packet + ETH_HLEN + (ip_header->ip_hl * 4));
        port = ntohs(tcp_header->dest);
        printf("Captured TCP Packet: Src: %s:%d, Dst: %s:%d\n",
               inet_ntoa(ip_header->ip_src), ntohs(tcp_header->source),
               inet_ntoa(ip_header->ip_dst), port);
    } else if (ip_header->ip_p == IPPROTO_UDP) {
        struct udphdr *udp_header = (struct udphdr *)(packet + ETH_HLEN + (ip_header->ip_hl * 4));
        port = ntohs(udp_header->dest);
        printf("Captured UDP Packet: Src: %s:%d, Dst: %s:%d\n",
               inet_ntoa(ip_header->ip_src), ntohs(udp_header->source),
               inet_ntoa(ip_header->ip_dst), port);
    } else {
        return; // Not interested in other protocols
    }

    if (should_allow_packet(ip_header, ip_header->ip_p, port)) {
        printf("Allowed\n");
    } else {
        printf("Blocked\n");
    }
}

void setup_rules() {
    // Add sample rules
    add_rule("TCP", 80, 1);  // Allow HTTP
    add_rule("TCP", 22, 1);  // Allow SSH
    add_rule("UDP", 53, 1);  // Allow DNS
    add_rule("UDP", 123, 0); // Block NTP
}

int main(int argc, char *argv[]) {
    char *dev = pcap_lookupdev(NULL);
    char errbuf[PCAP_ERRBUF_SIZE];

    if (dev == NULL) {
        fprintf(stderr, "Could not find default device: %s\n", errbuf);
        return 1;
    }

    printf("Using device: %s\n", dev);
    setup_rules();

    pcap_t *handle = pcap_open_live(dev, BUFSIZ, 1, 1000, errbuf);
    if (handle == NULL) {
        fprintf(stderr, "Could not open device %s: %s\n", dev, errbuf);
        return 1;
    }

    pcap_loop(handle, 0, packet_handler, NULL);
    pcap_close(handle);
    return 0;
}