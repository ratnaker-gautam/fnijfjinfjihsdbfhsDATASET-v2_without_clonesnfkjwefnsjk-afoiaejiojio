//GPT-4o-mini DATASET v1.0 Category: Unit converter ; Style: asynchronous
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <string.h>

typedef struct {
    double value;
    double result;
    char conversion_type[20];
} UnitConversion;

void *convert_temperature(void *arg) {
    UnitConversion *conv = (UnitConversion *)arg;
    if (strcmp(conv->conversion_type, "CtoF") == 0) {
        conv->result = (conv->value * 9.0 / 5.0) + 32.0;
    } else if (strcmp(conv->conversion_type, "FtoC") == 0) {
        conv->result = (conv->value - 32.0) * 5.0 / 9.0;
    }
    return NULL;
}

void *convert_length(void *arg) {
    UnitConversion *conv = (UnitConversion *)arg;
    if (strcmp(conv->conversion_type, "mToKm") == 0) {
        conv->result = conv->value / 1000.0;
    } else if (strcmp(conv->conversion_type, "KmToM") == 0) {
        conv->result = conv->value * 1000.0;
    }
    return NULL;
}

void *convert_weight(void *arg) {
    UnitConversion *conv = (UnitConversion *)arg;
    if (strcmp(conv->conversion_type, "gToLb") == 0) {
        conv->result = conv->value / 453.592;
    } else if (strcmp(conv->conversion_type, "LbToG") == 0) {
        conv->result = conv->value * 453.592;
    }
    return NULL;
}

void init_conversion(UnitConversion *conv, double value, const char *conversion_type) {
    conv->value = value;
    conv->result = 0.0;
    strncpy(conv->conversion_type, conversion_type, sizeof(conv->conversion_type) - 1);
    conv->conversion_type[sizeof(conv->conversion_type) - 1] = '\0';
}

void print_result(const UnitConversion *conv) {
    printf("Conversion Result: %.2f %s\n", conv->result, conv->conversion_type);
}

int main() {
    pthread_t threads[3];
    UnitConversion conversions[3];

    double temp_value = 100.0; // Example for temperature conversion
    init_conversion(&conversions[0], temp_value, "CtoF");
    pthread_create(&threads[0], NULL, convert_temperature, (void *)&conversions[0]);

    double length_value = 1500.0; // Example for length conversion
    init_conversion(&conversions[1], length_value, "mToKm");
    pthread_create(&threads[1], NULL, convert_length, (void *)&conversions[1]);

    double weight_value = 2000.0; // Example for weight conversion
    init_conversion(&conversions[2], weight_value, "gToLb");
    pthread_create(&threads[2], NULL, convert_weight, (void *)&conversions[2]);

    // Join all threads
    for (int i = 0; i < 3; i++) {
        pthread_join(threads[i], NULL);
    }

    // Print results
    print_result(&conversions[0]);
    print_result(&conversions[1]);
    print_result(&conversions[2]);

    return 0;
}