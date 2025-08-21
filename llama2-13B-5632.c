//LLAMA2-13B DATASET v1.0 Category: Password management ; Style: recursive
#include <stdio.h>
#include <string.h>
#include <stdlib.h>

#define MAX_PASSWORDS 10
#define MAX_LENGTH 20

struct password {
    char *name;
    char *password;
};

void add_password(struct password *passwords, int *num_passwords, const char *name, const char *password) {
    if (*num_passwords == MAX_PASSWORDS) {
        printf("Error: Maximum number of passwords reached\n");
        return;
    }

    passwords[(*num_passwords)++] = (struct password) {
        .name = name,
        .password = password
    };
}

void print_passwords(struct password *passwords, int num_passwords) {
    for (int i = 0; i < num_passwords; i++) {
        printf("%d: %s\n", i + 1, passwords[i].name);
    }
}

void change_password(struct password *passwords, int *num_passwords, int index, const char *new_password) {
    if (index < 0 || index >= *num_passwords) {
        printf("Error: Invalid password index\n");
        return;
    }

    passwords[index].password = new_password;
}

void remove_password(struct password *passwords, int *num_passwords, int index) {
    if (index < 0 || index >= *num_passwords) {
        printf("Error: Invalid password index\n");
        return;
    }

    for (int i = index; i < *num_passwords - 1; i++) {
        passwords[i] = passwords[i + 1];
    }

    *num_passwords -= 1;
}

int main() {
    int num_passwords = 0;
    struct password passwords[MAX_PASSWORDS];

    add_password(passwords, &num_passwords, "John", "Doe");
    add_password(passwords, &num_passwords, "Jane", "Smith");
    add_password(passwords, &num_passwords, "Bob", "Brown");

    print_passwords(passwords, num_passwords);

    change_password(passwords, &num_passwords, 1, "New password for Jane");

    print_passwords(passwords, num_passwords);

    remove_password(passwords, &num_passwords, 2);

    print_passwords(passwords, num_passwords);

    return 0;
}