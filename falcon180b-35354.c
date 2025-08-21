//Falcon-180B DATASET v1.0 Category: Antivirus scanner ; Style: Romeo and Juliet
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct {
    char *name;
    int length;
    int (*scan)(char *);
} Virus;

int scan_romeo(char *data) {
    char *romeo_signature = "ROMEO AND JULIET";
    int romeo_signature_length = strlen(romeo_signature);

    if (strncmp(data, romeo_signature, romeo_signature_length) == 0) {
        printf("Possible Romeo virus found!\n");
        return 1;
    }

    return 0;
}

int scan_juliet(char *data) {
    char *juliet_signature = "JULIET CAPULET";
    int juliet_signature_length = strlen(juliet_signature);

    if (strncmp(data, juliet_signature, juliet_signature_length) == 0) {
        printf("Possible Juliet virus found!\n");
        return 1;
    }

    return 0;
}

int main() {
    Virus romeo_virus = {"Romeo", sizeof("Romeo"), scan_romeo};
    Virus juliet_virus = {"Juliet", sizeof("Juliet"), scan_juliet};

    char *data = "Romeo, oh Romeo, wherefore art thou Romeo?";

    printf("Scanning for viruses...\n");
    if (romeo_virus.scan(data)) {
        printf("Found Romeo virus!\n");
    }

    if (juliet_virus.scan(data)) {
        printf("Found Juliet virus!\n");
    }

    return 0;
}