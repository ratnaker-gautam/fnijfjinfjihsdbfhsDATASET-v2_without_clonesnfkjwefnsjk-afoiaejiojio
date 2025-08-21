//GEMINI-pro DATASET v1.0 Category: Password Strength Checker ; Style: Donald Knuth
#include <stdio.h>
#include <stdlib.h>

int main(int argc, char *argv[])
{
    int i, j, k, l, m, n, o, p, q, r, s, t, u, v, w, x, y, z;
    char *password;

    if (argc < 2) {
        printf("Usage: %s <password>\n", argv[0]);
        return 1;
    }

    password = argv[1];

    i = strlen(password);
    if (i < 8) {
        printf("Password is too short.\n");
        return 1;
    }

    j = 0;
    for (k = 0; k < i; k++) {
        if (password[k] >= 'a' && password[k] <= 'z') {
            j++;
        }
    }

    if (j == 0) {
        printf("Password does not contain any lowercase letters.\n");
        return 1;
    }

    l = 0;
    for (m = 0; m < i; m++) {
        if (password[m] >= 'A' && password[m] <= 'Z') {
            l++;
        }
    }

    if (l == 0) {
        printf("Password does not contain any uppercase letters.\n");
        return 1;
    }

    n = 0;
    for (o = 0; o < i; o++) {
        if (password[o] >= '0' && password[o] <= '9') {
            n++;
        }
    }

    if (n == 0) {
        printf("Password does not contain any numbers.\n");
        return 1;
    }

    p = 0;
    for (q = 0; q < i; q++) {
        if (password[q] == '!' || password[q] == '@' || password[q] == '#' || password[q] == '$' || password[q] == '%' || password[q] == '^' || password[q] == '&' || password[q] == '*' || password[q] == '(' || password[q] == ')' || password[q] == '-' || password[q] == '_' || password[q] == '+' || password[q] == '=' || password[q] == '[' || password[q] == ']' || password[q] == '{' || password[q] == '}' || password[q] == '|' || password[q] == '\\' || password[q] == ':' || password[q] == ';' || password[q] == '"' || password[q] == '\'' || password[q] == ',' || password[q] == '.' || password[q] == '/' || password[q] == '<' || password[q] == '>' || password[q] == '?') {
            p++;
        }
    }

    if (p == 0) {
        printf("Password does not contain any special characters.\n");
        return 1;
    }

    r = j + l + n + p;
    s = i - r;
    t = s / 2;

    if (t > 0) {
        printf("Password is too weak.\n");
        return 1;
    }

    u = r / 4;
    v = u + t;

    if (v > 0) {
        printf("Password is too strong.\n");
        return 1;
    }

    w = r - v;
    x = i - w;

    if (x > 0) {
        printf("Password is too complex.\n");
        return 1;
    }

    y = w / 2;
    z = i - y;

    if (z > 0) {
        printf("Password is too simple.\n");
        return 1;
    }

    printf("Password is strong enough.\n");
    return 0;
}