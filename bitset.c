
#include <stdio.h>
typedef unsigned short bitSet;

bitSet makeBitSet() {
    return 0;
}

int bitValue(bitSet bs, int index) {
    return (bs >> index) & 1;
}

void displayBitSet(bitSet bs) {
    for (int i = 15; i >= 0; i--) {
        printf("%d", (bs >> i) & 1);
    }
    printf("\n");
}

void setBit(bitSet *bs, int index) {
    *bs |= (1 << index);
}

void clearBit(bitSet *bs, int index) {
    *bs &= ~(1 << index);
}

int main() {
    bitSet bs = makeBitSet();
    displayBitSet(bs);

    setBit(&bs, 5);
    displayBitSet(bs);

    setBit(&bs, 12);
    displayBitSet(bs);

    setBit(&bs, 2);
    displayBitSet(bs);

    clearBit(&bs, 5);
    displayBitSet(bs);

    clearBit(&bs, 8);
    displayBitSet(bs);

    printf("%d\n", bitValue(bs, 1));
    printf("%d\n", bitValue(bs, 2));

    return 0;
}
