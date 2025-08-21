//Falcon-180B DATASET v1.0 Category: Wi-Fi Signal Strength Analyzer ; Style: authentic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/socket.h>
#include <arpa/inet.h>
#include <netdb.h>
#include <pthread.h>

#define MAX_AP_NUM 50
#define MAX_SSID_LEN 32
#define MAX_BSSID_LEN 18
#define MAX_FREQ_NUM 15

struct ap_info {
    int freq;
    int level;
    char ssid[MAX_SSID_LEN];
    char bssid[MAX_BSSID_LEN];
};

struct ap_info ap_list[MAX_AP_NUM];
int ap_num = 0;

void *scan_thread(void *arg) {
    char cmd[100] = "iwlist wlan0 scan 2>/dev/null";
    FILE *fp = popen(cmd, "r");
    char buf[512];
    while (fgets(buf, sizeof(buf), fp)!= NULL) {
        if (ap_num >= MAX_AP_NUM) {
            break;
        }
        char *pos = strstr(buf, "ESSID:");
        if (pos == NULL) {
            continue;
        }
        pos += 7;
        char *end = strchr(pos, '\n');
        if (end == NULL) {
            continue;
        }
        *end = '\0';
        strncpy(ap_list[ap_num].ssid, pos, MAX_SSID_LEN);
        pos = strstr(buf, "Address: ");
        if (pos == NULL) {
            continue;
        }
        pos += 9;
        end = strchr(pos, '\n');
        if (end == NULL) {
            continue;
        }
        *end = '\0';
        strncpy(ap_list[ap_num].bssid, pos, MAX_BSSID_LEN);
        pos = strstr(buf, "Frequency:");
        if (pos == NULL) {
            continue;
        }
        pos += 10;
        end = strchr(pos, '\n');
        if (end == NULL) {
            continue;
        }
        *end = '\0';
        ap_list[ap_num].freq = atoi(pos);
        pos = strstr(buf, "Quality=");
        if (pos == NULL) {
            continue;
        }
        pos += 8;
        end = strchr(pos, '\n');
        if (end == NULL) {
            continue;
        }
        *end = '\0';
        ap_list[ap_num].level = atoi(pos);
        ap_num++;
    }
    pclose(fp);
}

int main() {
    int i, max_level = 0;
    for (i = 0; i < ap_num; i++) {
        if (ap_list[i].level > max_level) {
            max_level = ap_list[i].level;
        }
    }
    for (i = 0; i < ap_num; i++) {
        printf("AP %d: SSID=%s, BSSID=%s, Freq=%d, Level=%d\n",
               i, ap_list[i].ssid, ap_list[i].bssid, ap_list[i].freq, ap_list[i].level);
    }
    return 0;
}