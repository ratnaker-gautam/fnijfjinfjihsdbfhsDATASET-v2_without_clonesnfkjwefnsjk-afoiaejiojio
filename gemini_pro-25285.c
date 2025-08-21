//GEMINI-pro DATASET v1.0 Category: Temperature Converter ; Style: decentralized
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef enum {
  TYPE_CELSIUS,
  TYPE_FAHRENHEIT,
  TYPE_INVALID,
} temperature_type_t;

typedef struct {
  double value;
  temperature_type_t type;
} temperature_t;

temperature_t temperature_create(double value, temperature_type_t type) {
  temperature_t t;
  t.value = value;
  t.type = type;
  return t;
}

void temperature_print(const temperature_t *t) {
  printf("%f ", t->value);
  switch (t->type) {
  case TYPE_CELSIUS:
    printf("°C");
    break;
  case TYPE_FAHRENHEIT:
    printf("°F");
    break;
  default:
    printf("Unknown");
    break;
  }
}

bool temperature_is_valid(const temperature_t *t) {
  return t->type != TYPE_INVALID;
}

bool temperature_convert_to_celsius(temperature_t *t) {
  if (t->type != TYPE_FAHRENHEIT) {
    return false;
  }
  t->value = (t->value - 32) * 5 / 9;
  t->type = TYPE_CELSIUS;
  return true;
}

bool temperature_convert_to_fahrenheit(temperature_t *t) {
  if (t->type != TYPE_CELSIUS) {
    return false;
  }
  t->value = (t->value * 9 / 5) + 32;
  t->type = TYPE_FAHRENHEIT;
  return true;
}

int main(void) {
  temperature_t t1 = temperature_create(25.0, TYPE_CELSIUS);
  temperature_t t2 = temperature_create(77.0, TYPE_FAHRENHEIT);

  printf("Temperature 1: ");
  temperature_print(&t1);
  printf("\n");

  printf("Temperature 2: ");
  temperature_print(&t2);
  printf("\n");

  if (temperature_convert_to_fahrenheit(&t1)) {
    printf("Temperature 1 converted to Fahrenheit: ");
    temperature_print(&t1);
    printf("\n");
  }

  if (temperature_convert_to_celsius(&t2)) {
    printf("Temperature 2 converted to Celsius: ");
    temperature_print(&t2);
    printf("\n");
  }

  return 0;
}