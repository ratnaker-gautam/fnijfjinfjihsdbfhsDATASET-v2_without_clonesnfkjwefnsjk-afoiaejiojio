//Falcon-180B DATASET v1.0 Category: Intrusion detection system ; Style: puzzling
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_PATTERNS 10
#define MAX_PATTERN_LEN 100

struct pattern {
    char *pattern;
    int (*callback)(char *data);
};

int count_callback(char *data) {
    int count = 0;

    while (*data!= '\0') {
        if (*data == 'a' || *data == 'e' || *data == 'i' || *data == 'o' || *data == 'u') {
            count++;
        }
        data++;
    }

    return count;
}

int main() {
    struct pattern patterns[MAX_PATTERNS];
    int num_patterns = 0;
    char input_buffer[1024];
    char *token;

    // Initialize patterns
    patterns[num_patterns].pattern = "hello";
    patterns[num_patterns].callback = &count_callback;
    num_patterns++;

    // Read input from user
    printf("Enter input to be analyzed: ");
    fgets(input_buffer, sizeof(input_buffer), stdin);

    // Tokenize input
    token = strtok(input_buffer, " ");
    while (token!= NULL) {
        // Compare token to each pattern
        for (int i = 0; i < num_patterns; i++) {
            if (strstr(token, patterns[i].pattern)!= NULL) {
                // Pattern found, execute callback function
                patterns[i].callback(token);
            }
        }
        token = strtok(NULL, " ");
    }

    return 0;
}