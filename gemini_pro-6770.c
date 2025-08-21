//GEMINI-pro DATASET v1.0 Category: Packet Capturer with pcap library ; Style: portable
#include <pcap.h>
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <stdint.h>
#include <netinet/in.h>
#include <arpa/inet.h>

typedef struct {
  pcap_t *handle;
  int snap;
  char *filter;
  int promiscuous;
} capture_params_t;

static void usage(char *argv[]) {
  fprintf(stderr, "Usage: %s [options] <interface>\n", argv[0]);
  fprintf(stderr, "Options:\n");
  fprintf(stderr, "  -s <snap>         Snap length (default: 65535)\n");
  fprintf(stderr, "  -f <filter>       Packet filter (default: none)\n");
  fprintf(stderr, "  -p <promiscuous>  Promiscuous mode (default: 0)\n");
  exit(EXIT_FAILURE);
}

static int initialize_capture(capture_params_t *params) {
  if (!(params->handle = pcap_open_live(params->filter, params->snap, params->promiscuous, 1000, NULL))) {
    perror("pcap_open_live");
    return -1;
  }
  return 0;
}

static void handle_packet(u_char *user, const struct pcap_pkthdr *header, const u_char *packet) {
  uint32_t i, byte;
  printf("Packet captured at %s\n", ctime((const time_t *)&header->ts.tv_sec));
  printf("Length: %d bytes\n", header->len);
  printf("Data:\n");
  for (i = 0; i < header->len; i++) {
    byte = packet[i];
    printf("%02x ", byte);
    if (i % 16 == 15) {
      printf("\n");
    }
  }
  printf("\n\n");
}

static int start_capture(capture_params_t *params) {
  if (pcap_loop(params->handle, -1, handle_packet, NULL) < 0) {
    perror("pcap_loop");
    pcap_close(params->handle);
    return -1;
  }
  return 0;
}

static void close_capture(capture_params_t *params) {
  pcap_close(params->handle);
}

int main(int argc, char *argv[]) {
  capture_params_t params;
  int opt;

  params.snap = 65535;
  params.filter = NULL;
  params.promiscuous = 0;

  while ((opt = getopt(argc, argv, "s:f:p:")) != -1) {
    switch (opt) {
      case 's':
        params.snap = atoi(optarg);
        break;
      case 'f':
        params.filter = optarg;
        break;
      case 'p':
        params.promiscuous = atoi(optarg);
        break;
      default:
        usage(argv);
    }
  }

  if (optind >= argc) {
    usage(argv);
  }

  if (initialize_capture(&params) < 0) {
    exit(EXIT_FAILURE);
  }

  if (start_capture(&params) < 0) {
    exit(EXIT_FAILURE);
  }

  close_capture(&params);

  return EXIT_SUCCESS;
}