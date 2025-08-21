//Falcon-180B DATASET v1.0 Category: Mortgage Calculator ; Style: modular
#include<stdio.h>
#include<stdlib.h>
#include<math.h>

#define PI 3.14159

struct Mortgage{
    float principal;
    float interest_rate;
    float duration;
};

struct Mortgage create_mortgage(float p, float r, float d){
    struct Mortgage m;
    m.principal = p;
    m.interest_rate = r;
    m.duration = d;
    return m;
}

float calculate_monthly_payment(struct Mortgage m){
    float monthly_payment;
    monthly_payment = m.principal * (m.interest_rate / 1200) * pow(1 + (m.interest_rate / 1200), 12 * m.duration) / (pow(1 + (m.interest_rate / 1200), 12 * m.duration) - 1);
    return monthly_payment;
}

float calculate_total_interest(struct Mortgage m){
    float total_interest;
    total_interest = m.principal * m.interest_rate * m.duration;
    return total_interest;
}

void display_mortgage_details(struct Mortgage m){
    printf("Principal: $%.2f\n", m.principal);
    printf("Interest Rate: %.2f%%\n", m.interest_rate * 100);
    printf("Duration: %d years\n", m.duration);
    printf("Monthly Payment: $%.2f\n", calculate_monthly_payment(m));
    printf("Total Interest: $%.2f\n", calculate_total_interest(m));
}

int main(){
    float principal, interest_rate, duration;
    printf("Enter principal amount: ");
    scanf("%f", &principal);
    printf("Enter interest rate: ");
    scanf("%f", &interest_rate);
    printf("Enter duration in years: ");
    scanf("%f", &duration);

    struct Mortgage mortgage = create_mortgage(principal, interest_rate, duration);
    display_mortgage_details(mortgage);

    return 0;
}