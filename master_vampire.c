#include <stdio.h>
#include <stdlib.h>

int verify_hex_vampire(unsigned long long product, unsigned long long f1, unsigned long long f2, int fang_len, int prod_len) {
    int buckets[16] = {0};
    unsigned long long temp;

    temp = f1;
    for(int i = 0; i < fang_len; i++) {
        buckets[temp & 0xF]++;
        temp >>= 4;
    }

    temp = f2;
    for(int i = 0; i < fang_len; i++) {
        buckets[temp & 0xF]++;
        temp >>= 4;
    }

    temp = product;
    for(int i = 0; i < prod_len; i++) {
        buckets[temp & 0xF]--;
        temp >>= 4;
    }

    for(int i = 0; i < 16; i++) {
        if(buckets[i] != 0) return 0;
    }
    return 1;
}

int main() {
    printf("--- LAYER 1: 4-DIGIT HEX VAMPIRES (2-Digit Fangs) ---\n");
    for (unsigned long long f1 = 0x10; f1 <= 0xFF; f1++) {
        for (unsigned long long f2 = f1; f2 <= 0xFF; f2++) {
            if ((f1 & 0xF) == 0 && (f2 & 0xF) == 0) continue;
            unsigned long long product = f1 * f2;
            if (product >= 0x1000 && product <= 0xFFFF) {
                if (verify_hex_vampire(product, f1, f2, 2, 4)) {
                    printf("Decimal: %-9llu | Hex: 0x%04llX (Fangs: 0x%02llX x 0x%02llX)\n", product, product, f1, f2);
                }
            }
        }
    }
    fflush(stdout);

    printf("\n--- LAYER 2: 6-DIGIT HEX VAMPIRES (3-Digit Fangs) ---\n");
    for (unsigned long long f1 = 0x100; f1 <= 0xFFF; f1++) {
        for (unsigned long long f2 = f1; f2 <= 0xFFF; f2++) {
            if ((f1 & 0xF) == 0 && (f2 & 0xF) == 0) continue;
            unsigned long long product = f1 * f2;
            if (product >= 0x100000 && product <= 0xFFFFFF) {
                if (verify_hex_vampire(product, f1, f2, 3, 6)) {
                    printf("Decimal: %-9llu | Hex: 0x%06llX (Fangs: 0x%03llX x 0x%03llX)\n", product, product, f1, f2);
                }
            }
        }
    }
    fflush(stdout);

    printf("\n--- LAYER 3: 8-DIGIT HEX VAMPIRES (4-Digit Fangs) ---\n");
    for (unsigned long long val = 0x10000000ULL; val <= 0xFFFFFFFFULL; val++) {
        for (unsigned long long d = 0x1000ULL; d * d <= val; d++) {
            if (val % d == 0) {
                unsigned long long pair = val / d;
                if (pair > 0xFFFFULL) continue;
                if (d < 0x1000ULL) break;
                if ((d & 0xF) == 0 && (pair & 0xF) == 0) continue;

                if (verify_hex_vampire(val, d, pair, 4, 8)) {
                    printf("Decimal: %-9llu | Hex: 0x%08llX (Fangs: 0x%04llX x 0x%04llX)\n", val, val, d, pair);
                    fflush(stdout);
                    break; 
                }
            }
        }
    }
    return 0;
}
