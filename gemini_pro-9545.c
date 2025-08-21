//GEMINI-pro DATASET v1.0 Category: Wi-Fi Signal Strength Analyzer ; Style: dynamic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/ioctl.h>
#include <sys/socket.h>
#include <net/if.h>
#include <linux/wireless.h>

#define MAX_SSID_LEN 32
#define MAX_BSSID_LEN 6

struct wifi_signal {
	char ssid[MAX_SSID_LEN];
	unsigned char bssid[MAX_BSSID_LEN];
	int quality;
	int level;
};

static int compare_signal(const void *a, const void *b) {
	const struct wifi_signal *sa = a;
	const struct wifi_signal *sb = b;
	return sb->quality - sa->quality;
}

int main(int argc, char **argv) {
	struct iwreq req;
	int sockfd;
	struct wifi_signal signals[32];
	int num_signals = 0;
	int i;

	sockfd = socket(AF_INET, SOCK_DGRAM, 0);
	if (sockfd < 0) {
		perror("socket");
		return EXIT_FAILURE;
	}

	strcpy(req.ifr_name, "wlan0");
	req.u.data.pointer = (char *) signals;
	req.u.data.length = sizeof(signals);
	if (ioctl(sockfd, SIOCGIWSCAN, &req) < 0) {
		perror("ioctl");
		close(sockfd);
		return EXIT_FAILURE;
	}

	num_signals = req.u.data.length / sizeof(struct wifi_signal);
	qsort(signals, num_signals, sizeof(struct wifi_signal), compare_signal);

	printf("SSID\t\t\tBSSID\t\t\tQuality\tLevel\n");
	for (i = 0; i < num_signals; i++) {
		printf("%-32s%-17s%-8d%-5d\n",
			signals[i].ssid, signals[i].bssid,
			signals[i].quality, signals[i].level);
	}

	close(sockfd);
	return EXIT_SUCCESS;
}