//Falcon-180B DATASET v1.0 Category: Antivirus scanner ; Style: invasive
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <stdbool.h>

// Function to check if a string is a valid IP address
bool isValidIp(char *ip) {
    char *ptr;
    int octet = 0;

    ptr = strtok(ip, ".");
    while (ptr!= NULL) {
        int len = strlen(ptr);
        if (len > 0 && len <= 3) {
            for (int i = 0; i < len; i++) {
                if (!isdigit(ptr[i])) {
                    return false;
                }
            }
            octet++;
        } else {
            return false;
        }
        ptr = strtok(NULL, ".");
    }

    return octet == 4;
}

// Function to check if a string is a valid URL
bool isValidUrl(char *url) {
    int len = strlen(url);
    if (len < 7 || len > 2048) {
        return false;
    }

    char *ptr = strrchr(url, '.');
    if (ptr == NULL || (ptr - url) <= 1 || (ptr - url) >= len - 1) {
        return false;
    }

    return true;
}

// Function to check if a string is a valid email address
bool isValidEmail(char *email) {
    int len = strlen(email);
    if (len < 6 || len > 254) {
        return false;
    }

    char *ptr = strrchr(email, '@');
    if (ptr == NULL || (ptr - email) <= 0 || (ptr - email) >= len - 1) {
        return false;
    }

    ptr++;
    while (*ptr!= '\0') {
        if (!isdigit(*ptr) &&!isalpha(*ptr) && *ptr!= '.' && *ptr!= '-') {
            return false;
        }
        ptr++;
    }

    return true;
}

int main() {
    char input[1024];
    while (fgets(input, sizeof(input), stdin)!= NULL) {
        if (isValidIp(input)) {
            printf("Possible IP address: %s\n", input);
        } else if (isValidUrl(input)) {
            printf("Possible URL: %s\n", input);
        } else if (isValidEmail(input)) {
            printf("Possible email address: %s\n", input);
        }
    }

    return 0;
}