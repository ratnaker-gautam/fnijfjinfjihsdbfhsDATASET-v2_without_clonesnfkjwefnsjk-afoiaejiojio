//Falcon2-11B DATASET v1.0 Category: Searching algorithm ; Style: irregular
#include <stdio.h>
#include <string.h>

int main() {
    char str[100];
    char search_str[10];

    printf("Enter a string: ");
    fgets(str, sizeof(str), stdin);
    str[strcspn(str, "\n")] = '\0';  // Remove newline character

    printf("Enter a substring to search for: ");
    fgets(search_str, sizeof(search_str), stdin);
    search_str[strcspn(search_str, "\n")] = '\0';  // Remove newline character

    int found = 0;
    int start = 0;
    int end = strlen(str) - 1;

    while (start <= end) {
        int mid = (start + end) / 2;
        int mid_char = str[mid];

        if (mid_char == search_str[0]) {
            int match_found = 1;

            for (int i = 1; i <= strlen(search_str); i++) {
                if (search_str[i]!= str[mid + i]) {
                    match_found = 0;
                    break;
                }
            }

            if (match_found) {
                found = 1;
                start = mid + 1;
            } else {
                end = mid - 1;
            }
        } else if (mid_char < search_str[0]) {
            start = mid + 1;
        } else {
            end = mid - 1;
        }
    }

    if (found) {
        printf("Substring found at index %d.\n", start);
    } else {
        printf("Substring not found.\n");
    }

    return 0;
}