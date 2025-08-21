//MISTRAL-7B DATASET v1.0 Category: Secure Password Generator ; Style: scientific
#define PASSWORD_LENGTH 12
#define CHAR_SET_SIZE 4
#define NUM_CHAR_TYPES 4

typedef struct {
    unsigned int x, y, z, w;
} xorshift_rng_t;

void xorshift_rng_init(xorshift_rng_t *rng) {
    rng->x = 123456789;
    rng->y = 362436069;
    rng->z = 521288629;
    rng->w = 88675123;
}

unsigned int xorshift_rng(xorshift_rng_t *rng) {
    unsigned int t;

    t = rng->x ^ (rng->x << 11);
    rng->x = rng->y;
    rng->y = rng->z;
    rng->z = rng->w;
    rng->w = t ^ (t >> 19) ^ (t >> 31);

    return t;
}

char char_set[NUM_CHAR_TYPES][CHAR_SET_SIZE] = {
    {"!@#$%^&*()-+"},
    {"ABCDEFGHIJKLMNOPQRSTUVWXYZ"},
    {"abcdefghijklmnopqrstuvwxyz"},
    {"0123456789"}
};

void generate_password(char *password) {
    xorshift_rng_t rng;
    int i, j, char_type;

    xorshift_rng_init(&rng);

    for (i = 0; i < PASSWORD_LENGTH; i++) {
        char_type = xorshift_rng(&rng) % NUM_CHAR_TYPES;
        j = xorshift_rng(&rng) % CHAR_SET_SIZE;

        password[i] = char_set[char_type][j];
    }

    password[PASSWORD_LENGTH] = '\0';
}

int main() {
    char password[PASSWORD_LENGTH + 1];

    generate_password(password);

    printf("Generated Password: %s\n", password);

    return 0;
}