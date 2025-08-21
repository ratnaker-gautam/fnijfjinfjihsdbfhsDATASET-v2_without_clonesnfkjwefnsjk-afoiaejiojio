//GPT-4o-mini DATASET v1.0 Category: Network Packet Monitoring ; Style: Alan Turing
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <pcap.h>

#define MAX_PACKETS 1000
#define SNAP_LEN 1518

void packet_handler(u_char *args, const struct pcap_pkthdr *header, const u_char *packet) {
    // Cast the argument to a char pointer
    FILE *logfile = (FILE *)args;

    // Log packet information
    fprintf(logfile, "Packet length: %d\n", header->len);
    fprintf(logfile, "Captured length: %d\n", header->caplen);
    fprintf(logfile, "Timestamp: %ld.%ld\n", header->ts.tv_sec, header->ts.tv_usec);
    
    // Log packet content in hexadecimal format
    fprintf(logfile, "Packet data:\n");
    for (int i = 0; i < header->caplen; ++i) {
        fprintf(logfile, "%02x ", packet[i]);
        if ((i + 1) % 16 == 0) {
            fprintf(logfile, "\n");
        }
    }
    fprintf(logfile, "\n\n");
}

int main(int argc, char *argv[]) {
    // Check for necessary arguments
    if (argc != 2) {
        fprintf(stderr, "Usage: %s <interface>\n", argv[0]);
        return EXIT_FAILURE;
    }

    char *dev = argv[1];  // Network interface to capture packets from
    char errbuf[PCAP_ERRBUF_SIZE];  // Buffer to hold error messages
    pcap_t *handle;  // Packet capture handle

    // Open the capture interface
    handle = pcap_open_live(dev, SNAP_LEN, 1, 1000, errbuf);
    if (handle == NULL) {
        fprintf(stderr, "Could not open device %s: %s\n", dev, errbuf);
        return EXIT_FAILURE;
    }

    // Open logfile for writing event logs
    FILE *logfile = fopen("packet_log.txt", "w");
    if (logfile == NULL) {
        fprintf(stderr, "Could not open log file for writing.\n");
        pcap_close(handle);
        return EXIT_FAILURE;
    }

    // Capture packets
    fprintf(logfile, "Starting packet capture on interface: %s\n", dev);
    pcap_loop(handle, MAX_PACKETS, packet_handler, (u_char *)logfile);

    // Clean up
    fprintf(logfile, "Packet capture finished. Closing the logfile.\n");
    fclose(logfile);
    pcap_close(handle);
    return EXIT_SUCCESS;
}