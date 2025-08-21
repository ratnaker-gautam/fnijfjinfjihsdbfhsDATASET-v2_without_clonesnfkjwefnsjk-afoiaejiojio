//MISTRAL-7B DATASET v1.0 Category: Prime Number Generator ; Style: cheerful
#include <stdio.h>
#include <stdbool.h>
#include <math.h>
#include <time.h>
#include <stdlib.h>
#pragma pack(push, 1)
struct prime {
 int num;
 bool is_prime;
};
#define SIZE 10000
struct prime primes[SIZE];
void sieve_of_eratosthenes() {
 int limit = sqrt(SIZE) + 1;
 for (int i = 2; i <= limit; i++) {
 primes[i].num = i;
 primes[i].is_prime = true;
 }
 for (int i = 2; i <= limit; i++) {
 if (primes[i].is_prime) {
 for (int j = i * i; j <= SIZE; j += i) {
 primes[j].is_prime = false;
 }
 }
 }
}
bool is_prime(int num) {
 for (int i = 2; i <= sqrt(num); i++) {
 if (primes[i].num * primes[i].num > num) {
 break;
 }
 if (!primes[i].is_prime) {
 continue;
 }
 if (num % i == 0) {
 return false;
 }
 }
 return true;
}
int main() {
 srand(time(NULL));
 sieve_of_eratosthenes();
 int num, count = 0;
 printf("Cheerful Prime Numbers Generator v1.0.0\n");
 printf("-----------------------------------------\n");
 printf("Enter a number to check if it's prime or let me surprise you with a random prime number!\n");
 scanf("%d", &num);
 if (num < 0) {
 num = primes[rand() % SIZE].num;
 printf("Surprise! Here's a random prime number: %d\n", num);
 }
 if (is_prime(num)) {
 printf("%d is a prime number!\n", num);
 count++;
 } else {
 printf("%d is not a prime number.\n", num);
 }
 printf("Let's check some more numbers. Total count: %d\n", count);
 while (true) {
 int choice;
 printf("1. Check another number\n2. Exit\nEnter your choice: ");
 scanf("%d", &choice);
 if (choice == 1) {
 printf("Enter a number to check: ");
 scanf("%d", &num);
 if (num < 0) {
 num = primes[rand() % SIZE].num;
 printf("Surprise! Here's a random prime number: %d\n", num);
 }
 if (is_prime(num)) {
 printf("%d is a prime number!\n", num);
 count++;
 } else {
 printf("%d is not a prime number.\n", num);
 }
 } else if (choice == 2) {
 break;
 } else {
 printf("Invalid choice. Please try again.\n");
 }
 }
 printf("Goodbye and have a cheerful day!\n");
 primes[SIZE - 1].is_prime = false;
 return 0;
}
#pragma pack(pop)