//MISTRAL-7B DATASET v1.0 Category: Password Strength Checker ; Style: accurate
#include <stdio.h>
#include <stdlib.h>
#include <ctype.h>
#include <string.h>
#include <math.h>

#define HASH_SIZE 1000000011
#define MAX_CHARS 26
#define MIN_LENGTH 8
#define MIN_DIGITS 2
#define MIN_UPPER 2
#define MIN_LOWER 2
#define MIN_SPECIAL 1

unsigned long long zobrist_hash(const char* str, size_t length) {
    unsigned long long h = 0;
    for (size_t i = 0; i < length; ++i) {
        h = (h * 31 + tolower(*(str + i))) & (HASH_SIZE - 1);
    }
    return h;
}

void print_strength(int length, int digits, int upper, int lower, int special) {
    int strength = 0;

    if (length < MIN_LENGTH) {
        printf("Weak: Too short.\n");
        return;
    }

    strength += (length >= MIN_LENGTH) ? 1 : 0;

    if (digits < MIN_DIGITS) {
        printf("Weak: Too few digits.\n");
    } else {
        strength += 1;
    }

    if (upper < MIN_UPPER) {
        printf("Weak: Too few uppercase letters.\n");
    } else {
        strength += 1;
    }

    if (lower < MIN_LOWER) {
        printf("Weak: Too few lowercase letters.\n");
    } else {
        strength += 1;
    }

    if (special < MIN_SPECIAL) {
        printf("Weak: Too few special characters.\n");
    } else {
        strength += 1;
    }

    double complexity = pow(MAX_CHARS, length) / pow(MAX_CHARS, length - (double)digits) / pow(MAX_CHARS, length - (double)(digits + upper + lower + special));
    printf("Complexity: %.2f\n", complexity);

    if (strength == 5) {
        printf("Strong\n");
    } else {
        printf("Weak\n");
    }
}

int main() {
    char password[512];
    int length = 0, digits = 0, upper = 0, lower = 0, special = 0;

    printf("Enter your password: ");
    fgets(password, sizeof(password), stdin);
    password[strcspn(password, "\n")] = '\0';

    for (size_t i = 0; i < strlen(password); ++i) {
        switch (tolower(*(password + i))) {
            case '0':
            case '1':
            case '2':
            case '3':
            case '4':
            case '5':
            case '6':
            case '7':
            case '8':
            case '9':
                ++digits;
                break;
            case 'a':
            case 'b':
            case 'c':
            case 'd':
            case 'e':
            case 'f':
            case 'g':
            case 'h':
            case 'i':
            case 'j':
            case 'k':
            case 'l':
            case 'm':
            case 'n':
            case 'o':
            case 'p':
            case 'q':
            case 'r':
            case 's':
            case 't':
            case 'u':
            case 'v':
            case 'w':
            case 'x':
            case 'y':
            case 'z':
                ++lower;
                break;
            default:
                ++special;
                if (isdigit(*(password + i))) {
                    ++digits;
                }
                if (isupper(*(password + i))) {
                    ++upper;
                }
                break;
        }
    }

    length = strlen(password);
    print_strength(length, digits, upper, lower, special);

    return 0;
}