//GPT-4o-mini DATASET v1.0 Category: Firewall ; Style: peaceful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>
#include <netinet/ip.h>
#include <sys/socket.h>
#include <netinet/ip_icmp.h>
#include <pthread.h>

#define BUFFER_SIZE 8192
#define PORT 0 // 0 means all ports
#define BLACKLIST_SIZE 10

// A simple structure to keep track of blacklisted IPs
typedef struct {
    char *ip_addresses[BLACKLIST_SIZE];
    int count;
} Blacklist;

void init_blacklist(Blacklist *bl) {
    bl->count = 0;
}

int add_to_blacklist(Blacklist *bl, const char *ip) {
    if (bl->count < BLACKLIST_SIZE) {
        bl->ip_addresses[bl->count] = strdup(ip);
        bl->count++;
        return 0; // Successfully added
    }
    return -1; // Blacklist full
}

int is_blacklisted(Blacklist *bl, const char *ip) {
    for (int i = 0; i < bl->count; i++) {
        if (strcmp(bl->ip_addresses[i], ip) == 0) {
            return 1; // IP is blacklisted
        }
    }
    return 0; // IP is not blacklisted
}

void log_event(const char *event) {
    FILE *log_file = fopen("firewall.log", "a");
    if (log_file) {
        fprintf(log_file, "%s\n", event);
        fclose(log_file);
    }
}

void *packet_listener(void *arg) {
    int sockfd = *((int *)arg);
    struct sockaddr_in addr;
    socklen_t addr_len = sizeof(addr);
    char buffer[BUFFER_SIZE];

    while (1) {
        int packet_size = recvfrom(sockfd, buffer, BUFFER_SIZE, 0, (struct sockaddr *)&addr, &addr_len);
        if (packet_size < 0) {
            perror("Error receiving packet");
            continue;
        }

        struct iphdr *ip_header = (struct iphdr *)buffer;
        char src_ip[INET_ADDRSTRLEN];
        inet_ntop(AF_INET, &ip_header->saddr, src_ip, INET_ADDRSTRLEN);

        if (is_blacklisted((Blacklist *)arg, src_ip)) {
            log_event("Blocked packet from blacklisted IP: ");
            log_event(src_ip);
            continue;
        }

        log_event("Allowed packet from: ");
        log_event(src_ip);
    }
    return NULL;
}

int main() {
    // Initiate the firewall in a peaceful manner
    Blacklist bl;
    init_blacklist(&bl);

    // For demonstration, let's add some IPs to the blacklist
    add_to_blacklist(&bl, "192.168.1.10");
    add_to_blacklist(&bl, "10.0.0.5");

    // Create a raw socket for packet listening
    int sockfd = socket(AF_INET, SOCK_RAW, IPPROTO_IP);
    if (sockfd < 0) {
        perror("Socket creation failed");
        return EXIT_FAILURE;
    }

    // Set socket options
    int opt = 1;
    setsockopt(sockfd, IPPROTO_IP, IP_HDRINCL, &opt, sizeof(opt));

    struct sockaddr_in my_addr;
    my_addr.sin_family = AF_INET;
    my_addr.sin_addr.s_addr = INADDR_ANY; // Allow any incoming address
    my_addr.sin_port = htons(PORT);

    // Bind the socket
    if (bind(sockfd, (struct sockaddr *)&my_addr, sizeof(my_addr)) < 0) {
        perror("Bind failed");
        close(sockfd);
        return EXIT_FAILURE;
    }

    // Listen for packets in a separate thread
    pthread_t listener_thread;
    if (pthread_create(&listener_thread, NULL, packet_listener, &sockfd) != 0) {
        perror("Failed to create listener thread");
        close(sockfd);
        return EXIT_FAILURE;
    }

    // Await user input to exit gracefully
    printf("Firewall is running, type 'exit' to stop.\n");
    char command[10];
    while (1) {
        scanf("%s", command);
        if (strcmp(command, "exit") == 0) {
            break; // Exiting the loop to stop the firewall
        }
    }

    // Cleanup resources
    pthread_cancel(listener_thread);
    close(sockfd);
    printf("Firewall stopped.\n");

    // Free blacklisted IPs memory
    for (int i = 0; i < bl.count; i++) {
        free(bl.ip_addresses[i]);
    }

    return EXIT_SUCCESS;
}