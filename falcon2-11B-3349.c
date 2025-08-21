//Falcon2-11B DATASET v1.0 Category: URL Sanitizer ; Style: Ken Thompson
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_URL_LENGTH 1024

char* sanitize_url(char* url) {
    int len = strlen(url);
    if (len == 0) {
        return url;
    }

    char* sanitized_url = (char*)malloc(MAX_URL_LENGTH * sizeof(char));
    int i = 0;
    for (i = 0; i < len; i++) {
        if (url[i] == '%') {
            int hex_value = url[i+1] - '0';
            int octal_value = url[i+2] - '0';
            char hex_char;
            switch (hex_value) {
                case 0x0:
                    hex_char = '0';
                    break;
                case 0x1:
                    hex_char = '1';
                    break;
                case 0x2:
                    hex_char = '2';
                    break;
                case 0x3:
                    hex_char = '3';
                    break;
                case 0x4:
                    hex_char = '4';
                    break;
                case 0x5:
                    hex_char = '5';
                    break;
                case 0x6:
                    hex_char = '6';
                    break;
                case 0x7:
                    hex_char = '7';
                    break;
                case 0x8:
                    hex_char = '8';
                    break;
                case 0x9:
                    hex_char = '9';
                    break;
                case 0xa:
                    hex_char = 'a';
                    break;
                case 0xb:
                    hex_char = 'b';
                    break;
                case 0xc:
                    hex_char = 'c';
                    break;
                case 0xd:
                    hex_char = 'd';
                    break;
                case 0xe:
                    hex_char = 'e';
                    break;
                case 0xf:
                    hex_char = 'f';
                    break;
                default:
                    hex_char = '?';
            }
            int dec_value = hex_value * 16 + octal_value;
            sanitized_url[i] = dec_value % 10 + '0';
        } else {
            sanitized_url[i] = url[i];
        }
    }
    sanitized_url[i] = '\0';
    return sanitized_url;
}

int main() {
    char url[MAX_URL_LENGTH];
    printf("Enter a URL: ");
    fgets(url, sizeof(url), stdin);
    url[strcspn(url, "\n")] = '\0';
    char* sanitized_url = sanitize_url(url);
    printf("Sanitized URL: %s\n", sanitized_url);
    free(sanitized_url);
    return 0;
}