//GEMINI-pro DATASET v1.0 Category: Unit converter ; Style: Romeo and Juliet
// A tragic tale of love and conversion

#include <stdio.h>

// Our star-crossed units
enum Unit {
    Centimeter, Inch, Meter, Yard, Foot
};

// A function to convert from one unit to another
double convert(double value, enum Unit from, enum Unit to) {
    switch (from) {
        case Centimeter:
            switch (to) {
                case Centimeter: return value;
                case Inch: return value / 2.54;
                case Meter: return value / 100;
                case Yard: return value / 91.44;
                case Foot: return value / 30.48;
            }
        case Inch:
            switch (to) {
                case Centimeter: return value * 2.54;
                case Inch: return value;
                case Meter: return value / 39.37;
                case Yard: return value / 36;
                case Foot: return value / 12;
            }
        case Meter:
            switch (to) {
                case Centimeter: return value * 100;
                case Inch: return value * 39.37;
                case Meter: return value;
                case Yard: return value * 1.094;
                case Foot: return value * 3.281;
            }
        case Yard:
            switch (to) {
                case Centimeter: return value * 91.44;
                case Inch: return value * 36;
                case Meter: return value / 1.094;
                case Yard: return value;
                case Foot: return value * 3;
            }
        case Foot:
            switch (to) {
                case Centimeter: return value * 30.48;
                case Inch: return value * 12;
                case Meter: return value / 3.281;
                case Yard: return value / 3;
                case Foot: return value;
            }
    }
    return -1;
}

int main(void) {
    // Our star-crossed lovers
    double romeo = 175.3; // in centimeters
    double juliet = 68; // in inches

    // Their fateful conversion
    romeo = convert(romeo, Centimeter, Inch);
    juliet = convert(juliet, Inch, Centimeter);

    // Their tragic reunion
    if (romeo == juliet) {
        printf("Alas, Romeo and Juliet have finally united!\n");
    } else {
        printf("Woe is me, their love cannot be measured!\n");
    }

    return 0;
}