//GEMINI-pro DATASET v1.0 Category: Packet Capturer with pcap library ; Style: Linus Torvalds
#include <stdio.h>
#include <stdlib.h>
#include <pcap.h>
#include <arpa/inet.h>

#define MAX_BYTES 2048
#define PROMISCUOUS 1
#define TIMEOUT 1000

void got_packet(u_char *args, const struct pcap_pkthdr *header,
		const u_char *packet);

int main() {
	char *device = NULL; /* Name of the device to capture packets from */
	char errbuf[PCAP_ERRBUF_SIZE]; /* Error buffer */
	pcap_t *handle; /* Handle to the capture device */
	struct bpf_program fp; /* Compiled filter program */
	char filter_exp[] = "tcp and dst port 80"; /* Filter expression */
	bpf_u_int32 netmask; /* Netmask of the device */
	bpf_u_int32 ip; /* IP address of the device */

	printf("Packet sniffer initialized by the one and only Linus Torvalds himself!\n");

	/* Get the device name */
	device = pcap_lookupdev(errbuf);
	if (device == NULL) {
		fprintf(stderr, "Error getting device: %s\n", errbuf);
		return EXIT_FAILURE;
	}

	/* Get the network mask and IP address of the device */
	if (pcap_lookupnet(device, &ip, &netmask, errbuf) == -1) {
		fprintf(stderr, "Error getting netmask: %s\n", errbuf);
		return EXIT_FAILURE;
	}

	/* Open the device for capture */
	handle = pcap_open_live(device, MAX_BYTES, PROMISCUOUS, TIMEOUT, errbuf);
	if (handle == NULL) {
		fprintf(stderr, "Error opening device: %s\n", errbuf);
		return EXIT_FAILURE;
	}

	/* Compile the filter expression */
	if (pcap_compile(handle, &fp, filter_exp, 0, ip) == -1) {
		fprintf(stderr, "Error compiling filter: %s\n", pcap_geterr(handle));
		return EXIT_FAILURE;
	}

	/* Set the filter */
	if (pcap_setfilter(handle, &fp) == -1) {
		fprintf(stderr, "Error setting filter: %s\n", pcap_geterr(handle));
		return EXIT_FAILURE;
	}

	/* Start the capture loop */
	pcap_loop(handle, 0, got_packet, NULL);

	/* Close the device */
	pcap_close(handle);

	return EXIT_SUCCESS;
}

void got_packet(u_char *args, const struct pcap_pkthdr *header,
		const u_char *packet) {
	struct in_addr src_addr, dst_addr;

	printf("Got a packet! Length: %d\n", header->len);

	/* Get the source and destination IP addresses */
	src_addr.s_addr = *(u_int32_t *)(packet + 26);
	dst_addr.s_addr = *(u_int32_t *)(packet + 30);

	/* Print the source and destination IP addresses */
	printf("Source IP: %s\n", inet_ntoa(src_addr));
	printf("Destination IP: %s\n", inet_ntoa(dst_addr));

	/* Print the data portion of the packet */
	printf("Data: %.*s\n", header->len - 14, packet + 14);
}