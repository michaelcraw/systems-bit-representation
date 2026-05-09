
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

void bit_adder(int a, int b, int carry_in, int* sum, int* carry_out) {
    if ((a == 0) && (b == 0) && (carry_in == 0)) {
        *sum = 0; *carry_out = 0;
    } else if ((a == 0) && (b == 0) && (carry_in == 1)) {
        *sum = 1; *carry_out = 0;
    } else if ((a == 0) && (b == 1) && (carry_in == 0)) {
        *sum = 1; *carry_out = 0;
    } else if ((a == 0) && (b == 1) && (carry_in == 1)) {
        *sum = 0; *carry_out = 1;
    } else if ((a == 1) && (b == 0) && (carry_in == 0)) {
        *sum = 1; *carry_out = 0;
    } else if ((a == 1) && (b == 0) && (carry_in == 1)) {
        *sum = 0; *carry_out = 1;
    } else if ((a == 1) && (b == 1) && (carry_in == 0)) {
        *sum = 0; *carry_out = 1;
    } else if ((a == 1) && (b == 1) && (carry_in == 1)) {
        *sum = 1; *carry_out = 1;
    } else {
        printf("Error in full_adder\n");
        exit(1);
    }
}

void displayBits(int* bits, int n) {
    for (int i = 0; i < n; i++) {
        printf("%d", bits[i]);
    }
}

int* n_bit_adder(int* a, int* b, int n) {
    int* result = malloc(sizeof(int) * n);
    int carry = 0;
    for (int i = n - 1; i >= 0; i--) {
        int sum, cout;
        bit_adder(a[i], b[i], carry, &sum, &cout);
        result[i] = sum;
        carry = cout;
    }
    return result;
}

int* decToTwosComp(int num, int n) {
    int max = (1 << (n - 1)) - 1;
    int min = -(1 << (n - 1));
    if (num > max || num < min) {
        printf("Number %d out of range for %d-bit 2's complement.\n", num, n);
        exit(1);
    }
    int* bits = malloc(sizeof(int) * n);
    unsigned int mask = 1 << (n - 1);
    for (int i = 0; i < n; i++) {
        bits[i] = (num & mask) ? 1 : 0;
        mask >>= 1;
    }
    return bits;
}

int twosCompToDec(int* bits, int n) {
    int result = 0;
    int sign = bits[0];
    if (sign == 0) {
        for (int i = 0; i < n; i++) {
            result = (result << 1) | bits[i];
        }
    } else {
        // Invert bits
        int* inverted = malloc(sizeof(int) * n);
        for (int i = 0; i < n; i++) inverted[i] = bits[i] ? 0 : 1;

        // Add 1
        int* one = malloc(sizeof(int) * n);
        for (int i = 0; i < n - 1; i++) one[i] = 0;
        one[n - 1] = 1;

        int* resultBits = n_bit_adder(inverted, one, n);

        for (int i = 0; i < n; i++) {
            result = (result << 1) | resultBits[i];
        }
        result = -result;
        free(inverted); free(one); free(resultBits);
    }
    return result;
}

void addTester(int x, int y, int n) {
    int* a = decToTwosComp(x, n);
    int* b = decToTwosComp(y, n);
    printf("Convert to 2s comp\n");
    printf("  %d --> ", x); displayBits(a, n); printf("\n");
    printf("  %d --> ", y); displayBits(b, n); printf("\n");

    int* sum = n_bit_adder(a, b, n);
    printf("Add\n");
    printf("     "); displayBits(a, n); printf("\n");
    printf("  +  "); displayBits(b, n); printf("\n");
    printf("  =  "); displayBits(sum, n); printf("\n");

    int s = twosCompToDec(sum, n);
    printf("Convert back to decimal\n");
    printf("  "); displayBits(sum, n); printf(" --> %d\n\n\n", s);

    free(a); free(b); free(sum);
}

int main() {
    int n = 12;
    addTester(50, 5, n);
    addTester(60, 6, n);
    addTester(50, -5, n);
    addTester(-60, -6, n);

    n = 7;
    addTester(50, 5, n);
    addTester(60, 6, n);
    addTester(50, -5, n);
    addTester(-60, -6, n);
    return 0;
}
