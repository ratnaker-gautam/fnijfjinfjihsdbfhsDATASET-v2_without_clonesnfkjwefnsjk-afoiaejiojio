//GPT-4o-mini DATASET v1.0 Category: Packet Capturer with pcap library ; Style: distributed
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <pcap.h>
#include <arpa/inet.h>
#include <netinet/in.h>
#include <time.h>

#define MAX_PACKETS 1000
#define SNAPLEN 65535

void packet_handler(u_char *args, const struct pcap_pkthdr *header, const u_char *packet);
void log_packet(const struct pcap_pkthdr *header, const u_char *packet, const char *interface);

int main(int argc, char *argv[]) {
    if (argc < 3) {
        fprintf(stderr, "Usage: %s <interface> <output_file>\n", argv[0]);
        return EXIT_FAILURE;
    }

    char *interface = argv[1];
    char *output_file = argv[2];
    pcap_t *handle;
    char errbuf[PCAP_ERRBUF_SIZE];

    // Open the specified network interface for capturing
    handle = pcap_open_live(interface, SNAPLEN, 1, 1000, errbuf);
    if (handle == NULL) {
        fprintf(stderr, "Could not open device %s: %s\n", interface, errbuf);
        return EXIT_FAILURE;
    }

    // Open the output file for logging packets
    FILE *log_file = fopen(output_file, "w");
    if (!log_file) {
        fprintf(stderr, "Could not open output file %s\n", output_file);
        pcap_close(handle);
        return EXIT_FAILURE;
    }

    // Capture packets
    pcap_loop(handle, MAX_PACKETS, packet_handler, (u_char *)log_file);

    fclose(log_file);
    pcap_close(handle);
    return EXIT_SUCCESS;
}

void packet_handler(u_char *args, const struct pcap_pkthdr *header, const u_char *packet) {
    FILE *log_file = (FILE *)args;
    log_packet(header, packet, "Captured");
}

void log_packet(const struct pcap_pkthdr *header, const u_char *packet, const char *interface) {
    time_t timestamp = header->ts.tv_sec;
    struct tm *time_info = localtime(&timestamp);
    char time_str[20];
    strftime(time_str, sizeof(time_str), "%Y-%m-%d %H:%M:%S", time_info);

    // Log packet information
    fprintf(stdout, "[%s] %s: Packet captured: Length: %d bytes\n", time_str, interface, header->len);
    // Here you can log more packet info based on your requirements

    // Optionally write to log file
    FILE *log_file = fopen("packet_log.txt", "a");
    if (log_file != NULL) {
        fprintf(log_file, "[%s] %s: Packet captured: Length: %d bytes\n", time_str, interface, header->len);
        fclose(log_file);
    } else {
        fprintf(stderr, "Couldn't write to log file\n");
    }
}