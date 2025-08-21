//MISTRAL-7B DATASET v1.0 Category: Spam Detection System ; Style: grateful
#include <stdio.h>
#include <string.h>
#include <ctype.h>
#include <stdbool.h>
#include <stdlib.h>

#define MAX_MESSAGE_LENGTH 256
#define NUM_FILTERS 5

typedef struct Filter {
    char *keyword;
    size_t keyword_length;
    int sensitivity;
} Filter;

bool is_spam(const char *message, Filter filters[]) {
    for (size_t i = 0; i < NUM_FILTERS; i++) {
        size_t message_length = strlen(message);
        size_t filter_length = filters[i].keyword_length;
        int matches = 0;

        for (size_t j = 0; j <= message_length - filter_length; j++) {
            if (strncmp(&message[j], filters[i].keyword, filter_length) == 0) {
                matches++;

                if (matches > 1 && filters[i].sensitivity > 1) {
                    return true;
                }

                if (filters[i].sensitivity > 0) {
                    for (size_t k = j + filter_length; k < message_length; k++) {
                        if (isalpha(message[k])) {
                            continue;
                        } else if (isdigit(message[k]) && filters[i].sensitivity > 1) {
                            matches++;
                            if (matches > filters[i].sensitivity) {
                                return true;
                            }
                        } else {
                            break;
                        }
                    }
                }
            }
        }
    }

    return false;
}

int main() {
    Filter filters[NUM_FILTERS] = {
        {"hello", 5, 1},
        {"spam", 4, 1},
        {"viagra", 6, 2},
        {"money", 4, 2},
        {"free", 4, 3}
    };

    char message[MAX_MESSAGE_LENGTH];
    printf("Enter a message: ");
    fgets(message, MAX_MESSAGE_LENGTH, stdin);
    message[strcspn(message, "\n")] = '\0';

    if (is_spam(message, filters)) {
        printf("This message is a potential spam.\n");
    } else {
        printf("This message is not a spam.\n");
    }

    return 0;
}