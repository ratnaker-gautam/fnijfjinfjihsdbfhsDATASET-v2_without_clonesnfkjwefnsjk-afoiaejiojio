//Falcon2-11B DATASET v1.0 Category: Password management ; Style: artistic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <getopt.h>
#include <openssl/evp.h>
#include <openssl/rand.h>

char* generate_password(int length) {
    char* password = (char*) malloc(length * sizeof(char));
    for (int i = 0; i < length; i++) {
        password[i] = 'a' + rand() % 26;
    }
    return password;
}

void store_password(char* password) {
    int salt_length = 16;
    char* salt = (char*) malloc(salt_length * sizeof(char));
    unsigned char* salt_bytes = (unsigned char*) salt;
    RAND_bytes(salt_bytes, salt_length);
    printf("Password: %s\n", password);
    EVP_MD_CTX* context = EVP_MD_CTX_create();
    EVP_DigestInit_ex(context, EVP_sha256(), NULL);
    EVP_DigestUpdate(context, password, strlen(password));
    EVP_DigestUpdate(context, salt, salt_length);
    EVP_DigestFinal_ex(context, password, &(salt_length));
    fprintf(stdout, "Salt: %s\n", password);
    fprintf(stdout, "Password: %s\n", password);
    fwrite(password, sizeof(char), strlen(password), stdout);
    fclose(stdout);
    EVP_MD_CTX_free(context);
    free(salt);
}

int main(int argc, char* argv[]) {
    char* password = NULL;
    int length = 16;
    int option;

    while ((option = getopt(argc, argv, "l:"))!= -1) {
        switch (option) {
            case 'l':
                length = atoi(optarg);
                break;
            default:
                abort();
        }
    }

    if (length <= 0) {
        length = 16;
    }

    password = generate_password(length);
    store_password(password);
    free(password);
    return 0;
}