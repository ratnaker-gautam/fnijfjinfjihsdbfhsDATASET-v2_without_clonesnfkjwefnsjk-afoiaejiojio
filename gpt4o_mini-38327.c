//GPT-4o-mini DATASET v1.0 Category: Network Packet Monitoring ; Style: asynchronous
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <pcap.h>
#include <pthread.h>
#include <signal.h>

#define SNAP_LEN 1518  // max number of bytes we want to capture
#define PACKET_COUNT_TO_CAPTURE 10

volatile sig_atomic_t stop_signal = 0;

void handle_sigint(int sig) {
    stop_signal = 1;
}

// Function to handle packet capture
void *capture_packets(void *arg) {
    char *dev = (char *)arg; // network device to sniff
    char errbuf[PCAP_ERRBUF_SIZE];
    pcap_t *handle;

    // Open the capture device
    handle = pcap_open_live(dev, SNAP_LEN, 1, 1000, errbuf);
    if (handle == NULL) {
        fprintf(stderr, "Could not open device %s: %s\n", dev, errbuf);
        return NULL;
    }

    struct pcap_pkthdr header;
    const u_char *packet;
    int packet_count = 0;

    while (!stop_signal && packet_count < PACKET_COUNT_TO_CAPTURE) {
        packet = pcap_next(handle, &header); // get the next packet
        if (packet == NULL) {
            continue; // no packets captured
        }
        printf("Packet captured: Length: %d bytes\n", header.len);
        packet_count++;
    }

    pcap_close(handle);
    return NULL;
}

// Function to print usage instructions
void print_usage(char *prog_name) {
    fprintf(stderr, "Usage: %s <interface>\n", prog_name);
}

int main(int argc, char *argv[]) {
    if (argc != 2) {
        print_usage(argv[0]);
        return EXIT_FAILURE;
    }

    char *dev = argv[1];
    
    // Setup signal handling for graceful termination
    signal(SIGINT, handle_sigint);

    pthread_t capture_thread;
    
    // Create the packet capture thread
    if (pthread_create(&capture_thread, NULL, capture_packets, dev) != 0) {
        perror("Failed to create capture thread");
        return EXIT_FAILURE;
    }

    // Wait for capture thread to complete
    if (pthread_join(capture_thread, NULL) != 0) {
        perror("Failed to join capture thread");
        return EXIT_FAILURE;
    }

    printf("Packet capturing completed.\n");
    return EXIT_SUCCESS;
}