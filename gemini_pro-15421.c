//GEMINI-pro DATASET v1.0 Category: Firewall ; Style: retro
/*--------------------------------------------------------------------------------------
|  _____               _____                      __  __ _______ _____ _   _ _____
| |_   _|__   ___   |_   _|___  ___ ___   __ _  |  \/  |_   _/ ____| | | | ____|
|   | | __| / _ \    | | / _ \/ __/ __| / _` | | |\/| | | | | (___ | | | |  _|
|   | | |_ |  __/   | ||  __/\__ \__ \| (_| | | |  | | | |  \___ \| |_| | |___
|   |_|\__| \___|    |_| \___||___/___/ \__,_| |_|  |_| |_|  |____/ \___/|_____|

Portable C Firewall.

(C) 2023 Sam The Programmer https://samtheprogrammer.com

License: MIT License (https://opensource.org/licenses/MIT)

----------------------------------------------------------------------------------------*/

#include <stdio.h>
#include <stdint.h>
#include <string.h>
#include <stdlib.h>

// A structure to represent a firewall rule
typedef struct firewall_rule {
    uint32_t src_ip;
    uint32_t dest_ip;
    uint16_t src_port;
    uint16_t dest_port;
    char protocol; // 't' for TCP, 'u' for UDP
    char action; // 'a' for allow, 'd' for deny
} firewall_rule_t;

// Initialize the firewall
int init_firewall(firewall_rule_t rules[], int num_rules) {
    for (int i = 0; i < num_rules; i++) {
        if (rules[i].src_ip == 0 || rules[i].dest_ip == 0 || rules[i].src_port == 0 || rules[i].dest_port == 0) {
            return -1;
        }
        if (rules[i].protocol != 't' && rules[i].protocol != 'u') {
            return -1;
        }
        if (rules[i].action != 'a' && rules[i].action != 'd') {
            return -1;
        }
    }
    return 0;
}

// Check if a packet is allowed by the firewall
int check_packet(firewall_rule_t rules[], int num_rules, uint32_t src_ip, uint32_t dest_ip, uint16_t src_port, uint16_t dest_port, char protocol) {
    for (int i = 0; i < num_rules; i++) {
        if (rules[i].src_ip == src_ip && rules[i].dest_ip == dest_ip && rules[i].src_port == src_port && rules[i].dest_port == dest_port) {
            if (rules[i].protocol == protocol) {
                return rules[i].action == 'a';
            }
        }
    }
    return 0;
}

// Main function
int main() {
    // Define the firewall rules
    firewall_rule_t rules[] = {
        {0x01010101, 0x02020202, 80, 80, 't', 'a'},
        {0x03030303, 0x04040404, 443, 443, 't', 'a'},
        {0x05050505, 0x06060606, 22, 22, 't', 'd'},
        {0x07070707, 0x08080808, 25, 25, 'u', 'a'},
    };

    int num_rules = sizeof(rules) / sizeof(firewall_rule_t);

    // Initialize the firewall
    if (init_firewall(rules, num_rules) != 0) {
        printf("Error initializing the firewall.\n");
        return -1;
    }

    // Check if a packet is allowed by the firewall
    if (check_packet(rules, num_rules, 0x01010101, 0x02020202, 80, 80, 't')) {
        printf("Packet allowed.\n");
    } else {
        printf("Packet denied.\n");
    }

    return 0;
}