//LLAMA2-13B DATASET v1.0 Category: Phone Book ; Style: happy
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_NAME_LEN 20
#define MAX_PHONE_LEN 20

struct phone_book {
    char name[MAX_NAME_LEN];
    char phone[MAX_PHONE_LEN];
};

int main() {
    struct phone_book *pb;
    int i, j;

    // Create a new phone book
    pb = malloc(sizeof(struct phone_book));
    if (pb == NULL) {
        printf("Error: Memory allocation failed!\n");
        return 1;
    }

    // Set up the phone book
    for (i = 0; i < 10; i++) {
        // Generate a random name and phone number
        srand(time(NULL));
        snprintf(pb[i].name, MAX_NAME_LEN, "Happy %d", i);
        snprintf(pb[i].phone, MAX_PHONE_LEN, "+1234567890 %d", i);

        // Print the phone book entry
        printf("Name: %s\nPhone: %s\n", pb[i].name, pb[i].phone);
    }

    // Add a new entry to the phone book
    struct phone_book new_entry;
    snprintf(new_entry.name, MAX_NAME_LEN, "Happy %d", i);
    snprintf(new_entry.phone, MAX_PHONE_LEN, "+1234567890 %d", i);
    pb = realloc(pb, (i + 1) * sizeof(struct phone_book));
    if (pb == NULL) {
        printf("Error: Memory reallocation failed!\n");
        return 1;
    }
    pb[i] = new_entry;

    // Print the updated phone book
    for (j = 0; j < i + 1; j++) {
        printf("Name: %s\nPhone: %s\n", pb[j].name, pb[j].phone);
    }

    // Free the memory
    free(pb);

    return 0;
}