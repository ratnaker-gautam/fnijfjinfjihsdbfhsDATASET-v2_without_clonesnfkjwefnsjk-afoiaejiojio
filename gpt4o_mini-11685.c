//GPT-4o-mini DATASET v1.0 Category: Bitwise operations ; Style: high level of detail
#include <stdio.h>
#include <stdint.h>

// Define an enumeration for feature flags
typedef enum {
    FEATURE_ONE = 1 << 0, // 0001
    FEATURE_TWO = 1 << 1, // 0010
    FEATURE_THREE = 1 << 2, // 0100
    FEATURE_FOUR = 1 << 3, // 1000
} FeatureFlags;

// Function to enable a feature
void enableFeature(uint8_t *flags, FeatureFlags feature) {
    *flags |= feature; // Use bitwise OR to enable the feature
}

// Function to disable a feature
void disableFeature(uint8_t *flags, FeatureFlags feature) {
    *flags &= ~feature; // Use bitwise AND with NOT to disable the feature
}

// Function to check if a feature is enabled
int isFeatureEnabled(uint8_t flags, FeatureFlags feature) {
    return (flags & feature) != 0; // Use bitwise AND to check the status of the feature
}

// Function to display enabled features
void displayEnabledFeatures(uint8_t flags) {
    printf("Enabled Features:\n");
    if (isFeatureEnabled(flags, FEATURE_ONE)) {
        printf(" - Feature One\n");
    }
    if (isFeatureEnabled(flags, FEATURE_TWO)) {
        printf(" - Feature Two\n");
    }
    if (isFeatureEnabled(flags, FEATURE_THREE)) {
        printf(" - Feature Three\n");
    }
    if (isFeatureEnabled(flags, FEATURE_FOUR)) {
        printf(" - Feature Four\n");
    }
}

// Function to toggle a feature
void toggleFeature(uint8_t *flags, FeatureFlags feature) {
    *flags ^= feature; // Use bitwise XOR to toggle the feature
}

// Main function
int main() {
    uint8_t featureFlags = 0; // Initialize all features to disabled

    // Enable some features
    enableFeature(&featureFlags, FEATURE_ONE);
    enableFeature(&featureFlags, FEATURE_THREE);
    
    printf("After enabling Feature One and Feature Three:\n");
    displayEnabledFeatures(featureFlags);
    
    // Toggle Feature One
    toggleFeature(&featureFlags, FEATURE_ONE);
    
    printf("\nAfter toggling Feature One:\n");
    displayEnabledFeatures(featureFlags);
    
    // Disable Feature Two (not enabled yet, so nothing will change)
    disableFeature(&featureFlags, FEATURE_TWO);
    
    printf("\nAfter trying to disable Feature Two:\n");
    displayEnabledFeatures(featureFlags);
    
    // Enable Feature Four
    enableFeature(&featureFlags, FEATURE_FOUR);
    
    printf("\nAfter enabling Feature Four:\n");
    displayEnabledFeatures(featureFlags);
    
    // Final state of all features
    printf("\nFinal state of features (bitwise representation):\n");
    printf("Hexadecimal: 0x%02X\n", featureFlags);
    printf("Binary: ");
    for (int i = 7; i >= 0; i--) {
        printf("%d", (featureFlags >> i) & 1);
    }
    printf("\n");

    return 0;
}