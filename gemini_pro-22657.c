//GEMINI-pro DATASET v1.0 Category: Antivirus scanner ; Style: genius
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define SIGNATURE_COUNT 10

typedef struct signature {
    char *name;
    char *pattern;
    size_t length;
} signature;

signature signatures[SIGNATURE_COUNT] = {
    {"EICAR Test Signature", "X5O!P%@AP[4\\PZX54(P^)7CC)7}$EICAR-STANDARD-ANTIVIRUS-TEST-FILE!$H+H*"},
    {"Macro Virus Signature", "WordBasic\\Module\\AutoOpen\\Sub\\AutoOpen()\\Function\\EnumDir\\FunctionName\\Document"},
    {"Melissa Virus Signature", "This document contains macros that may contain viruses."},
    {"Nimda Virus Signature", "Referer: http://www.google.com/search?q="},
    {"Code Red Virus Signature", "If you decide to not pay, you will be sorry"},
    {"SQL Slammer Virus Signature", "<!--#include file=\"/etc/passwd\"-->"},
    {"Sasser Virus Signature", "Sasser.A"},
    {"MyDoom Virus Signature", "MyDoom@USA.com"},
    {"Storm Worm Signature", "230.0.0.0"},
    {"Conficker Worm Signature", "downloader.exe"}
};

int scan_file(FILE *fp) {
    char buffer[4096];
    while (fread(buffer, sizeof(char), sizeof(buffer), fp) > 0) {
        for (size_t i = 0; i < SIGNATURE_COUNT; i++) {
            if (strstr(buffer, signatures[i].pattern)) {
                return 1;
            }
        }
    }
    return 0;
}

int main(int argc, char *argv[]) {
    if (argc < 2) {
        printf("Usage: %s <filename>\n", argv[0]);
        return 1;
    }

    FILE *fp = fopen(argv[1], "rb");
    if (fp == NULL) {
        perror("fopen");
        return 1;
    }

    int infected = scan_file(fp);
    fclose(fp);

    if (infected) {
        printf("File %s is infected!\n", argv[1]);
    } else {
        printf("File %s is clean.\n", argv[1]);
    }

    return 0;
}