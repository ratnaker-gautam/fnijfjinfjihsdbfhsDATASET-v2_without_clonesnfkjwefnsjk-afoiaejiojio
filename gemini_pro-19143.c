//GEMINI-pro DATASET v1.0 Category: Packet Capturer with pcap library ; Style: mind-bending
#include <pcap.h>
#include <stdlib.h>
#include <string.h>
#include <stdio.h>
#include <time.h>

#define SNAPLEN 65535
#define PROMISC 1

/* Callback function to capture packets and print them in a mind-bending way */
void packet_handler(
    u_char* userdata, const struct pcap_pkthdr* header, const u_char* packet)
{
    // Get the current time
    time_t now = time(NULL);
    struct tm* tm_now = localtime(&now);

    // Print a random ASCII art representation of a mind
    printf("\n");
    printf("   .-""""""""""-. \n");
    printf("  /                    \\           __..._.-`\n");
    printf(" /^  ___            ___  ^\\        _/`  _  _ `\n");
    printf("/ | /   \\\\          //   \ |       `. / .-'`.._.'\n");
    printf("\\\\| /     ))    ((     |//        \ \\`-._`'-.-\`\n");
    printf(" /^ \\_.._/      \_.._// ^\\        .' \\`-.`'--.._\n");
    printf("/ __/`-'            `-\\__ \\       /  \\ `.`-. ,'_.-.\n");
    printf("| _/                     \_ |      |    `-..'..-'`\n");
    printf("\\                         /       `-.   \ \ \n");
    printf(" /  _.._                _.._  \\        .'`-..`-._\n");
    printf("/.-'      `-.._.._..-'      `-.\\      /       _,-'\n");
    printf("  `---......______________......---'      `----'  \n\n");

    // Print the packet information
    printf("Packet received at: %s", asctime(tm_now));
    printf("Packet length: %d bytes\n", header->len);

    // Print the packet data in a random way
    for (int i = 0; i < header->len; i++)
    {
        // Print the byte value in a random color
        printf("\033[%dm%02x ", rand() % 7 + 31, packet[i]);
    }

    printf("\n\n");
}

int main()
{
    // Open the default network interface for packet capture
    char errbuf[PCAP_ERRBUF_SIZE];
    pcap_t* handle = pcap_open_live(NULL, SNAPLEN, PROMISC, 1000, errbuf);
    if (handle == NULL)
    {
        fprintf(stderr, "Error opening the network interface: %s\n", errbuf);
        exit(1);
    }

    // Set a filter to capture all packets
    struct bpf_program filter;
    if (pcap_compile(handle, &filter, "tcp or udp or icmp", 1, 0) < 0)
    {
        fprintf(stderr, "Error compiling the filter: %s\n", pcap_geterr(handle));
        pcap_close(handle);
        exit(1);
    }
    if (pcap_setfilter(handle, &filter) < 0)
    {
        fprintf(stderr, "Error setting the filter: %s\n", pcap_geterr(handle));
        pcap_close(handle);
        exit(1);
    }

    // Start the packet capture loop
    pcap_loop(handle, -1, packet_handler, NULL);

    // Close the network interface
    pcap_close(handle);

    return 0;
}