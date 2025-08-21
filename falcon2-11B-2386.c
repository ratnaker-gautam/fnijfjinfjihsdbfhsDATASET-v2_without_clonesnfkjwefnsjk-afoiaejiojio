//Falcon2-11B DATASET v1.0 Category: String manipulation ; Style: visionary
#include <stdio.h>
#include <string.h>
#include <stdlib.h>

int main() {
    FILE *fp = fopen("strings.txt", "r");
    if (fp == NULL) {
        printf("Error opening file.\n");
        return 1;
    }

    char data[100];
    fgets(data, sizeof(data), fp);
    fclose(fp);

    printf("First 10 characters:\n");
    for (int i = 0; i < 10; i++) {
        printf("%c", data[i]);
    }

    char modified_string[] = "Hello, World!";
    char *ptr = data;
    for (int i = 0; i < strlen(modified_string); i++) {
        data[i] = modified_string[i];
    }

    printf("Modified string:\n");
    printf("%s", data);

    char reversed_string[] = "zzYnK uoy,er'uoy rof dna,yb";
    char *ptr2 = data;
    for (int i = strlen(data) - 1; i >= 0; i--) {
        data[i] = ptr2[i];
    }

    printf("Reversed string:\n");
    printf("%s", data);

    char encrypted_string[] = "Hlw Wrld!";
    char *ptr3 = data;
    for (int i = 0; i < strlen(encrypted_string); i++) {
        data[i] = encrypted_string[i] + 100;
    }

    printf("Encrypted string:\n");
    printf("%s", data);

    char decrypted_string[] = "Hello, World!";
    char *ptr4 = data;
    for (int i = 0; i < strlen(decrypted_string); i++) {
        data[i] = decrypted_string[i] - 100;
    }

    printf("Decrypted string:\n");
    printf("%s", data);

    return 0;
}