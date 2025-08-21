//MISTRAL-7B DATASET v1.0 Category: Prime Number Generator ; Style: protected
#define MAX_LIMIT 10000
#define MIN_LIMIT 2

typedef struct {
    int value;
    int is_prime;
} number_t;

static int is_prime_helper(int number);
static number_t* generate_primes(int limit, number_t* primes, int* count);

void print_primes(number_t* primes, int count) {
    for (int i = 0; i < count; i++) {
        if (primes[i].is_prime) {
            printf("%d ", primes[i].value);
        }
    }
    printf("\n");
}

static int is_prime_helper(int number) {
    if (number <= 1) {
        return 0;
    }
    for (int divisor = 2; divisor * divisor <= number; divisor++) {
        if (number % divisor == 0) {
            return 0;
        }
    }
    return 1;
}

static number_t* generate_primes(int limit, number_t* primes, int* count) {
    for (int number = MIN_LIMIT; number <= limit; number++) {
        if (is_prime_helper(number)) {
            if (*count < MAX_LIMIT / sizeof(number_t)) {
                primes[*count].value = number;
                primes[*count].is_prime = 1;
                (*count)++;
            } else {
                break;
            }
        }
    }
    return primes;
}

int main() {
    number_t primes[MAX_LIMIT / sizeof(number_t)];
    int count = 0;

    number_t* result = generate_primes(MAX_LIMIT, primes, &count);

    print_primes(primes, count);

    return 0;
}