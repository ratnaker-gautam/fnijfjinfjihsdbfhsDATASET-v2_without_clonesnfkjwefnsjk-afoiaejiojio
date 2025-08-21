//GPT-4o-mini DATASET v1.0 Category: Checksum Calculator ; Style: Romeo and Juliet
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LENGTH 1024

void declare_heartbreak();
int calculate_checksum(const char *data);
void lovers_dare(const char *data);

int main() {
    char *data = malloc(MAX_LENGTH);
    
    if (!data) {
        printf("Oh, woe is me! Memory could not be allocated.\n");
        return -1;
    }

    printf("Gather 'round, gentlefolk, to hear a tale of love so bright,\n");
    printf("A data string of sweet delight, from whence shall we take our flight.\n");
    printf("Alas! Enter the data string, and let our lovers unite:\n");
    fgets(data, MAX_LENGTH, stdin);
    
    // Remove trailing newline
    data[strcspn(data, "\n")] = 0;

    lovers_dare(data);

    free(data);
    return 0;
}

void declare_heartbreak() {
    printf("But hark! A melancholy truth doth rear, \n");
    printf("Checksum shall reveal if love is sincere.\n");
    printf("A tale of digits, through trials we learn, \n");
}

int calculate_checksum(const char *data) {
    int sum = 0;
    for (int i = 0; data[i] != '\0'; i++) {
        sum += data[i];
    }
    return sum % 256; // Return valid checksum
}

void lovers_dare(const char *data) {
    printf("The data string hath been bestowed upon us:\n");
    printf("'%s'\n", data);
    
    declare_heartbreak();
    
    int checksum = calculate_checksum(data);
    printf("Let us calculate the checksum, a matter of importance it seems:\n");
    printf("The checksum of our love's token doth yield: %d\n", checksum);
    
    if (checksum == 0) {
        printf("Alas! The checksum hath spoken, with zero as its call,\n");
        printf("A signal of betrayal, 'tis a love that may fall.\n");
    } else {
        printf("With joy we embrace a non-zero fate,\n");
        printf("For love sustains us, together we’ll create.\n");
    }

    printf("Thus ends our calculation, where numbers and hearts intertwine.\n");
    printf("May love guide thee, and numbers forever shine.\n");
}