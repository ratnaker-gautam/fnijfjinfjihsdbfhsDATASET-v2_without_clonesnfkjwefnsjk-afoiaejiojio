//GEMINI-pro DATASET v1.0 Category: Intrusion detection system ; Style: accurate
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <pcap.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <fcntl.h>
#include <sys/ioctl.h>

#define BUF_SIZE 1024
#define MAX_EVENTS 10

int main(int argc, char *argv[]) {
    pcap_t *handle;
    char *dev, *filter, *filename;
    bpf_u_int32 net, mask;
    struct bpf_program fp;
    char errbuf[PCAP_ERRBUF_SIZE];

    if (argc != 4) {
        printf("Usage: %s <interface> <filter> <filename>\n", argv[0]);
        return -1;
    }
    dev = argv[1];
    filter = argv[2];
    filename = argv[3];

    handle = pcap_open_live(dev, BUF_SIZE, 1, 1000, errbuf);
    if (handle == NULL) {
        fprintf(stderr, "Error opening device: %s\n", errbuf);
        return -1;
    }

    if (pcap_compile(handle, &fp, filter, 0, net) == -1) {
        fprintf(stderr, "Error compiling filter: %s\n", pcap_geterr(handle));
        return -1;
    }

    if (pcap_setfilter(handle, &fp) == -1) {
        fprintf(stderr, "Error setting filter: %s\n", pcap_geterr(handle));
        return -1;
    }

    int fd = open(filename, O_WRONLY | O_CREAT | O_TRUNC, 0644);
    if (fd == -1) {
        fprintf(stderr, "Error opening file: %s\n", filename);
        return -1;
    }

    pcap_loop(handle, -1, pcap_dump, (unsigned char *)fd);
    close(fd);
    pcap_close(handle);

    return 0;
}