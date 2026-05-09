
#include <stdio.h>

void displayFloatBitsAndSciNotation(float theFloat) {
    unsigned int* bits = (unsigned int*)&theFloat;
    unsigned int value = *bits;

    unsigned int sign = (value >> 31) & 1;
    unsigned int exponent = (value >> 23) & 0xFF;
    unsigned int mantissa = value & 0x7FFFFF;

    // Print raw bits
    printf("%d ", sign);
    for (int i = 7; i >= 0; i--) {
        printf("%d", (exponent >> i) & 1);
    }
    printf(" ");
    for (int i = 22; i >= 0; i--) {
        printf("%d", (mantissa >> i) & 1);
    }
    printf("\n");

    // Compute scientific notation
    int actualExp = (int)exponent - 127;

    // Print scientific notation
    if (sign == 1) printf(" -");
    else printf(" +");

    printf("1.");
    for (int i = 22; i >= 0; i--) {
        printf("%d", (mantissa >> i) & 1);
    }
    printf(" x2^ %d\n\n", actualExp);
}

int main() {
    float x = -5.8125;
    displayFloatBitsAndSciNotation(x);

    float y = +0.75;
    displayFloatBitsAndSciNotation(y);

    float z = -1.5;
    displayFloatBitsAndSciNotation(z);

    return 0;
}

