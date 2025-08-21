//LLAMA2-13B DATASET v1.0 Category: Phone Book ; Style: random
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <math.h>

#define MAX_NAME_LEN 256
#define MAX_PHONE_LEN 64

struct phone_book {
    char name[MAX_NAME_LEN];
    char phone[MAX_PHONE_LEN];
};

int main() {
    struct phone_book pb[10];
    int i, j, k;
    char name[MAX_NAME_LEN];
    char phone[MAX_PHONE_LEN];

    // Initialize phone book
    for (i = 0; i < 10; i++) {
        pb[i].name[0] = '\0';
        pb[i].phone[0] = '\0';
    }

    // Generate random names and phone numbers
    for (i = 0; i < 10; i++) {
        // Generate random name
        for (j = 0; j < MAX_NAME_LEN; j++) {
            name[j] = 'a' + (rand() % 26);
        }

        // Generate random phone number
        for (j = 0; j < MAX_PHONE_LEN; j++) {
            phone[j] = '0' + (rand() % 10);
        }

        // Add to phone book
        strcpy(pb[i].name, name);
        strcpy(pb[i].phone, phone);
    }

    // Print phone book
    for (i = 0; i < 10; i++) {
        printf("%s %s\n", pb[i].name, pb[i].phone);
    }

    // Generate random search queries
    for (i = 0; i < 10; i++) {
        // Generate random name and phone number
        for (j = 0; j < MAX_NAME_LEN; j++) {
            name[j] = 'a' + (rand() % 26);
        }

        for (j = 0; j < MAX_PHONE_LEN; j++) {
            phone[j] = '0' + (rand() % 10);
        }

        // Search in phone book
        for (k = 0; k < 10; k++) {
            if (strcmp(pb[k].name, name) == 0) {
                printf("Found %s %s\n", pb[k].name, pb[k].phone);
                break;
            }
        }

        // Print not found message if not found
        if (k == 10) {
            printf("Not found %s %s\n", name, phone);
        }
    }

    return 0;
}