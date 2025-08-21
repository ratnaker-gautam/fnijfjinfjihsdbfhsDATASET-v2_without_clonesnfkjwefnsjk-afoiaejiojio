//LLAMA2-13B DATASET v1.0 Category: Recursive ; Style: secure
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <unistd.h>

#define MAX_PASSWD_LEN 20
#define MAX_USERNAME_LEN 20

struct user {
    char username[MAX_USERNAME_LEN];
    char password[MAX_PASSWD_LEN];
};

int verify_credentials(struct user *user) {
    int ret = 0;

    // Generate a random password hash
    char hash[20];
    generate_hash(hash, user->password);

    // Check if the provided password matches the stored hash
    if (strcmp(hash, user->password) == 0) {
        ret = 1;
    }

    return ret;
}

void generate_hash(char *hash, const char *password) {
    int i;
    for (i = 0; i < 20; i++) {
        hash[i] = password[i] ^ (i % 2 ? 0x12 : 0x23);
    }
}

int main() {
    struct user user = {
        .username = "john",
        .password = "password123"
    };

    if (verify_credentials(&user) == 1) {
        printf("Access granted!\n");
    } else {
        printf("Invalid credentials.\n");
    }

    return 0;
}