//GEMINI-pro DATASET v1.0 Category: Wi-Fi Signal Strength Analyzer ; Style: innovative
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <string.h>

typedef enum {
	WIFI_LEVEL_NONE,
	WIFI_LEVEL_WEAK,
	WIFI_LEVEL_MODERATE,
	WIFI_LEVEL_GOOD,
	WIFI_LEVEL_EXCELLENT
} wifi_signal_level_t;

typedef struct {
	char *ssid;
	char *bssid;
	int rssi;
	wifi_signal_level_t level;
} wifi_network_t;

void print_wifi_signal_strength(const wifi_network_t *network) {
	printf("SSID: %s\n", network->ssid);
	printf("BSSID: %s\n", network->bssid);
	printf("RSSI: %d\n", network->rssi);
	switch (network->level) {
		case WIFI_LEVEL_NONE:
			printf("Level: None\n");
			break;
		case WIFI_LEVEL_WEAK:
			printf("Level: Weak\n");
			break;
		case WIFI_LEVEL_MODERATE:
			printf("Level: Moderate\n");
			break;
		case WIFI_LEVEL_GOOD:
			printf("Level: Good\n");
			break;
		case WIFI_LEVEL_EXCELLENT:
			printf("Level: Excellent\n");
			break;
	}
	printf("\n");
}

int main(int argc, char **argv) {
	if (argc < 2) {
		printf("Usage: %s <network-interface>\n", argv[0]);
		return 1;
	}

	const char *interface = argv[1];

	// Open the network interface
	FILE *fp = fopen(interface, "r");
	if (fp == NULL) {
		perror("fopen");
		return 1;
	}

	// Read the network interface data
	char line[1024];
	while (fgets(line, sizeof(line), fp) != NULL) {
		// Parse the network interface data
		char *ssid = NULL;
		char *bssid = NULL;
		int rssi = 0;
		wifi_signal_level_t level = WIFI_LEVEL_NONE;

		if (strstr(line, "ESSID:") != NULL) {
			ssid = strstr(line, "ESSID:") + strlen("ESSID:");
		}

		if (strstr(line, "BSSID:") != NULL) {
			bssid = strstr(line, "BSSID:") + strlen("BSSID:");
		}

		if (strstr(line, "level:") != NULL) {
			char *level_str = strstr(line, "level:") + strlen("level:");
			rssi = atoi(level_str);
		}

		if (rssi >= -90) {
			level = WIFI_LEVEL_EXCELLENT;
		} else if (rssi >= -80) {
			level = WIFI_LEVEL_GOOD;
		} else if (rssi >= -70) {
			level = WIFI_LEVEL_MODERATE;
		} else if (rssi >= -60) {
			level = WIFI_LEVEL_WEAK;
		} else {
			level = WIFI_LEVEL_NONE;
		}

		// Print the network interface data
		wifi_network_t network = {
			.ssid = ssid,
			.bssid = bssid,
			.rssi = rssi,
			.level = level
		};
		print_wifi_signal_strength(&network);
	}

	// Close the network interface
	fclose(fp);

	return 0;
}