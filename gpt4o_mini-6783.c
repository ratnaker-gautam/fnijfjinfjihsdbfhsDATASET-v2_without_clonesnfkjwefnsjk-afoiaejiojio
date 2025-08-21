//GPT-4o-mini DATASET v1.0 Category: Subnet Calculator ; Style: funny
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>

#define MAX_IP_LENGTH 16
#define MAX_SUBNET_LENGTH 16

// Fun fact: A subnet calculator is like a GPS for your network; it helps you not get lost!

void print_intro() {
    printf("===============================================\n");
    printf("          Welcome to the Subnet Calculator!\n");
    printf("          (No, we're not digging holes)\n");
    printf("===============================================\n");
}

void print_outro() {
    printf("===============================================\n");
    printf("         Thanks for using Subnet Calculator!\n");
    printf("                (We'll send a postcard!)\n");
    printf("===============================================\n");
}

int is_valid_ip(const char *ip) {
    int num, dots = 0;
    char *ptr;

    ptr = strtok((char *)ip, ".");
    while (ptr) {
        if (!isdigit(*ptr)) return 0; // Check if it's a number
        num = atoi(ptr);              // Convert string to int
        if (num < 0 || num > 255) return 0; // Check range
        ptr = strtok(NULL, ".");
        if (ptr) dots++;
    }
    return dots == 3; // There should be exactly 3 dots
}

int is_valid_subnet(const char *subnet) {
    int num = atoi(subnet);
    return (num >= 0 && num <= 32);
}

void calculate_subnet(const char *ip, const char *subnet) {
    int subnet_mask = atoi(subnet);
    unsigned long subnet_decimal = (unsigned long)(pow(2, subnet_mask) - 1) << (32 - subnet_mask);

    printf("Calculating subnet...\n");
    printf("For IP: %s with Subnet Mask: /%s\n", ip, subnet);
    printf("Subnet Decimal Representation: %lu\n", subnet_decimal);

    printf("Subnet in Binary: ");
    for (int i = 31; i >= 0; i--) {
        printf("%lu", (subnet_decimal >> i) & 1);
        if (i % 8 == 0) printf(" "); // Pretty print every byte
    }
    printf("\n");
}

void get_user_input(char *ip, char *subnet) {
    printf("Please enter your IP address (e.g., 192.168.1.1): ");
    fgets(ip, MAX_IP_LENGTH, stdin);
    ip[strcspn(ip, "\n")] = 0; // Remove trailing newline

    // Validating the entered IP address
    while (!is_valid_ip(ip)) {
        printf("Oh no! That's not a valid IP address. Please try again: ");
        fgets(ip, MAX_IP_LENGTH, stdin);
        ip[strcspn(ip, "\n")] = 0;
    }

    printf("Please enter your subnet mask (0-32): ");
    fgets(subnet, MAX_SUBNET_LENGTH, stdin);
    subnet[strcspn(subnet, "\n")] = 0;

    // Validating the entered subnet mask
    while (!is_valid_subnet(subnet)) {
        printf("Oops! That subnet mask is out of range. Please enter a valid subnet mask (0-32): ");
        fgets(subnet, MAX_SUBNET_LENGTH, stdin);
        subnet[strcspn(subnet, "\n")] = 0;
    }
}

int main() {
    char ip[MAX_IP_LENGTH];
    char subnet[MAX_SUBNET_LENGTH];

    print_intro();
    get_user_input(ip, subnet);
    calculate_subnet(ip, subnet);
    print_outro();

    return 0;
}