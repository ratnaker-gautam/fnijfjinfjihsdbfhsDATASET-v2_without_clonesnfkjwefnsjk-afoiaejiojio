//GPT-4o-mini DATASET v1.0 Category: Firewall ; Style: curious
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>
#include <netinet/ip.h> 
#include <linux/tcp.h>
#include <sys/socket.h>
#include <sys/types.h>
#include <errno.h>

#define BUFFER_SIZE 65536
#define PORT 8080
#define FORWARD_PORT 9090

void handle_firewall_rule(const char *protocol, const char *ip, int action) {
    // Just a playful mimic of rule handling, 
    // not a real firewall implementation
    printf("Handling rule:\n");
    printf("Protocol: %s\n", protocol);
    printf("IP: %s\n", ip);
    printf("Action: %s\n\n", action == 1 ? "ALLOW" : "DENY");
}

int create_socket() {
    int sock = socket(AF_INET, SOCK_RAW, IPPROTO_TCP);
    if (sock < 0) {
        perror("Socket creation failed");
        exit(EXIT_FAILURE);
    }
    return sock;
}

void set_socket_options(int sock) {
    int opt = 1;
    if (setsockopt(sock, IPPROTO_IP, IP_HDRINCL, &opt, sizeof(opt)) < 0) {
        perror("Setting socket options failed");
        close(sock);
        exit(EXIT_FAILURE);
    }
}

struct sockaddr_in setup_address() {
    struct sockaddr_in addr;
    memset(&addr, 0, sizeof(addr));
    addr.sin_family = AF_INET;
    addr.sin_addr.s_addr = INADDR_ANY;
    addr.sin_port = htons(PORT);
    return addr;
}

void log_packet(struct iphdr *iph, const char *action) {
    struct in_addr src, dest;
    src.s_addr = iph->saddr;
    dest.s_addr = iph->daddr;
    
    printf("Packet %s: From %s to %s\n", action, inet_ntoa(src), inet_ntoa(dest));
}

void process_packet(unsigned char *buffer, int size) {
    struct iphdr *iph = (struct iphdr *)buffer;
    
    if (iph->protocol == IPPROTO_TCP) {
        log_packet(iph, "allowed");
        handle_firewall_rule("TCP", inet_ntoa(*(struct in_addr*)&iph->saddr), 1);
    } else {
        log_packet(iph, "denied");
        handle_firewall_rule("OTHER", inet_ntoa(*(struct in_addr*)&iph->saddr), 0);
    }
}

void run_firewall() {
    int sock = create_socket();
    set_socket_options(sock);

    struct sockaddr_in addr = setup_address();
    if (bind(sock, (struct sockaddr *)&addr, sizeof(addr)) < 0) {
        perror("Bind failed");
        close(sock);
        exit(EXIT_FAILURE);
    }

    unsigned char *buffer = (unsigned char *)malloc(BUFFER_SIZE);
    if (buffer == NULL) {
        perror("Buffer allocation failed");
        close(sock);
        exit(EXIT_FAILURE);
    }

    printf("Firewall running on port %d. Monitoring packets...\n", PORT);
    
    while (1) {
        int data_size = recvfrom(sock, buffer, BUFFER_SIZE, 0, NULL, NULL);
        if (data_size < 0) {
            perror("Packet reception failed");
            free(buffer);
            close(sock);
            exit(EXIT_FAILURE);
        }

        process_packet(buffer, data_size);
    }

    free(buffer);
    close(sock);
}

int main() {
    run_firewall();
    return 0;
}