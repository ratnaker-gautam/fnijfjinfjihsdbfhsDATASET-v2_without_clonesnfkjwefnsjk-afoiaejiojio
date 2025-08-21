//MISTRAL-7B DATASET v1.0 Category: Password Strength Checker ; Style: Claude Shannon
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <math.h>
#define MIN_LENGTH 8
#define MAX_ENTROPY 4

typedef struct {
    int length;
    char chars[26][128];
} char_histogram;

void init_histogram(char_histogram *histo, const char *password) {
    int i, j;
    for (i = 0; i < 26; i++) memset(histo->chars[i], 0, sizeof(histo->chars[0]));

    for (i = 0; i < histo->length; i++) {
        int index = (int)password[i] - 'a';
        histo->chars[index][histo->chars[index][0]++] = password[i];
    }
}

double calculate_entropy(char_histogram histo) {
    double entropy = 0.0;
    int total_chars = 0;

    for (int i = 0; i < 26; i++) {
        double probability = (double)(histo.chars[i][0]) / histo.length;
        entropy += probability * log2(probability);
        total_chars += histo.chars[i][0];
    }

    entropy *= -1;
    entropy += log2(1.0 + (double)(histo.length - total_chars) / histo.length);

    return entropy;
}

int is_complex(const char *password) {
    int lower = 0, upper = 0, digit = 0, special = 0;

    for (int i = 0; i < strlen(password); i++) {
        if (password[i] >= 'a' && password[i] <= 'z') lower++;
        else if (password[i] >= 'A' && password[i] <= 'Z') upper++;
        else if (isdigit(password[i])) digit++;
        else special++;
    }

    return lower > 0 && upper > 0 && digit > 0 && special > 0;
}

int main() {
    char password[MIN_LENGTH + 1];
    char_histogram histo;
    double entropy, random_num;

    srand(time(NULL));

    printf("Enter a password: ");
    fgets(password, sizeof(password), stdin);
    password[strcspn(password, "\n")] = '\0';

    if (strlen(password) < MIN_LENGTH) {
        printf("Password too short! Minimum length is %d.\n", MIN_LENGTH);
        return 1;
    }

    init_histogram(&histo, password);
    entropy = calculate_entropy(histo);

    if (is_complex(password)) {
        random_num = (double)rand() / RAND_MAX;
        if (random_num < exp(-entropy / MAX_ENTROPY)) {
            printf("Weak password! Entropy: %.2f, Complexity: %s\n", entropy, is_complex(password) ? "strong" : "weak");
        } else {
            printf("Strong password! Entropy: %.2f, Complexity: %s\n", entropy, is_complex(password) ? "strong" : "weak");
        }
    } else {
        printf("Weak password! Complexity: %s\n", is_complex(password) ? "strong" : "weak");
    }

    return 0;
}