//Gemma-7B DATASET v1.0 Category: Secure Password Generator ; Style: scientific
#include <stdio.h>
#include <stdlib.h>
#include <openssl/sha.h>
#include <unistd.h>
#include <time.h>

#define DISTRIBUTION_UPPERCASE 0.2
#define DISTRIBUTION_LOWERCASE 0.3
#define DISTRIBUTION_NUMBER 0.2
#define DISTRIBUTION_SYMBOL 0.1

#define PASSWORD_LENGTH 12

void generate_password(void)
{
    unsigned char seed = rand() % 256;
    srand(seed);

    unsigned char hash[SHA256_DIGEST_LENGTH];
    SHA256_CTX sha256;
    SHA256_Init(&sha256);
    SHA256_Update(&sha256, seed, sizeof(seed));
    SHA256_Final(hash, &sha256);

    char password[PASSWORD_LENGTH];
    for (int i = 0; i < PASSWORD_LENGTH; i++)
    {
        int character_type = rand() % 4;
        switch (character_type)
        {
            case 0:
                password[i] = 'a' + rand() % 26;
                break;
            case 1:
                password[i] = 'A' + rand() % 26;
                break;
            case 2:
                password[i] = '0' + rand() % 10;
                break;
            case 3:
                password[i] = '!'+rand() % 33;
                break;
        }
    }

    password[PASSWORD_LENGTH - 1] = '\0';
    printf("Generated password: %s\n", password);
}

int main(void)
{
    generate_password();
    return 0;
}