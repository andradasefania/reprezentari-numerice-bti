#include <stdio.h>
#include <string.h>

#define MAX_BITS 64
#define MAX_STR 256

/* Parseaza manual un sir de caractere intr-un numar intreg (fara atoi/strtol) */
int parse_int(const char *str, long long *out) {
    int i = 0, sign = 1;
    long long result = 0;

    if (str[0] == '\0') return 0;

    if (str[0] == '-') {
        sign = -1;
        i = 1;
    } else if (str[0] == '+') {
        i = 1;
    }

    if (str[i] == '\0') return 0;

    for (; str[i] != '\0'; i++) {
        if (str[i] < '0' || str[i] > '9') return 0;
        result = result * 10 + (str[i] - '0');
    }

    *out = result * sign;
    return 1;
}

/* Conversie manuala din zecimal (fara semn) in binar pe `bits` biti */
void dec_to_bin_unsigned(unsigned long long val, int bits, char *out) {
    for (int i = bits - 1; i >= 0; i--) {
        out[i] = (val % 2) ? '1' : '0';
        val /= 2;
    }
    out[bits] = '\0';
}

/* Afiseaza impartirile succesive la 2 pentru o valoare nenegativa */
void print_bin_steps(unsigned long long val) {
    if (val == 0) {
        printf("      0 / 2 = 0, rest 0\n");
        return;
    }
    unsigned long long temp = val;
    while (temp > 0) {
        printf("      %llu / 2 = %llu, rest %llu\n", temp, temp / 2, temp % 2);
        temp /= 2;
    }
    printf("      (Se citesc resturile de jos in sus si se completeaza cu 0 la stanga)\n");
}

/* Calculeaza 2^exp manual */
unsigned long long power_of_2(int exp) {
    unsigned long long res = 1;
    for (int i = 0; i < exp; i++) {
        res *= 2;
    }
    return res;
}

/* 1. Complement fata de 1 (C1) */
int to_C1(long long n, int bits, char *out, int show_steps) {
    long long max_val = (long long)(power_of_2(bits - 1) - 1);
    long long min_val = -max_val;

    if (n < min_val || n > max_val) return 0;

    if (show_steps) {
        printf("\n[Pasi C1 pe %d biti pentru %lld]\n", bits, n);
        printf("  Interval valid: [%lld, %lld]\n", min_val, max_val);
    }

    if (n >= 0) {
        dec_to_bin_unsigned((unsigned long long)n, bits, out);
        if (show_steps) {
            printf("  Pas 1: Numarul este pozitiv, deci C1 coincide cu reprezentarea binara.\n");
            print_bin_steps((unsigned long long)n);
            printf("  Rezultat C1: %s\n", out);
        }
    } else {
        unsigned long long abs_n = (unsigned long long)(-n);
        dec_to_bin_unsigned(abs_n, bits, out);
        if (show_steps) {
            printf("  Pas 1: Convertim modulul |%lld| = %llu in binar pe %d biti:\n", n, abs_n, bits);
            print_bin_steps(abs_n);
            printf("  Binar |%lld|: %s\n", n, out);
        }

        for (int i = 0; i < bits; i++) {
            out[i] = (out[i] == '0') ? '1' : '0';
        }

        if (show_steps) {
            printf("  Pas 2: Inversam toti bitii (0 -> 1, 1 -> 0):\n");
            printf("  Rezultat C1: %s\n", out);
        }
    }
    return 1;
}

/* 2. Complement fata de 2 (C2) */
int to_C2(long long n, int bits, char *out, int show_steps) {
    long long max_val = (long long)(power_of_2(bits - 1) - 1);
    long long min_val = -(long long)power_of_2(bits - 1);

    if (n < min_val || n > max_val) return 0;

    if (show_steps) {
        printf("\n[Pasi C2 pe %d biti pentru %lld]\n", bits, n);
        printf("  Interval valid: [%lld, %lld]\n", min_val, max_val);
    }

    if (n >= 0) {
        dec_to_bin_unsigned((unsigned long long)n, bits, out);
        if (show_steps) {
            printf("  Pas 1: Numarul este pozitiv, deci C2 coincide cu reprezentarea binara.\n");
            print_bin_steps((unsigned long long)n);
            printf("  Rezultat C2: %s\n", out);
        }
    } else if (n == min_val) {
        out[0] = '1';
        for (int i = 1; i < bits; i++) out[i] = '0';
        out[bits] = '\0';
        if (show_steps) {
            printf("  Caz special: %lld este limita inferioara (-2^%d).\n", n, bits - 1);
            printf("  Reprezentarea este 1 urmat de %d zerouri.\n", bits - 1);
            printf("  Rezultat C2: %s\n", out);
        }
    } else {
        unsigned long long abs_n = (unsigned long long)(-n);
        char bin_abs[MAX_BITS + 1];
        dec_to_bin_unsigned(abs_n, bits, bin_abs);

        /* Calculam C1 fara sa dublam afisarea pasilor */
        to_C1(n, bits, out, 0);

        if (show_steps) {
            printf("  Pas 1: Modulul |%lld| = %llu in binar pe %d biti: %s\n", n, abs_n, bits, bin_abs);
            printf("  Pas 2: Inversam bitii (obtinem C1):              %s\n", out);
            printf("  Pas 3: Adunam 1 la C1 (C2 = C1 + 1):\n");
            printf("         %s + 1\n", out);
        }

        int carry = 1;
        for (int i = bits - 1; i >= 0 && carry; i--) {
            if (out[i] == '0') {
                out[i] = '1';
                carry = 0;
            } else {
                out[i] = '0';
                carry = 1;
            }
        }

        if (show_steps) {
            printf("  Rezultat C2: %s\n", out);
        }
    }
    return 1;
}

/* Extrage cifrele zecimale ale unui numar nenegativ intr-un vector */
int extract_digits(unsigned long long n, int *digits) {
    if (n == 0) {
        digits[0] = 0;
        return 1;
    }
    int temp[32], count = 0;
    while (n > 0) {
        temp[count++] = (int)(n % 10);
        n /= 10;
    }
    for (int i = 0; i < count; i++) {
        digits[i] = temp[count - 1 - i];
    }
    return count;
}

/* 3. Reprezentare BCD (8421) */
int to_BCD(long long n, char *out, int show_steps) {
    if (n < 0) return 0;

    int digits[32];
    int count = extract_digits((unsigned long long)n, digits);
    char nibble[5];
    out[0] = '\0';

    if (show_steps) {
        printf("\n[Pasi BCD (8421) pentru %lld]\n", n);
        printf("  Pas 1: Codificam fiecare cifra zecimala separat pe 4 biti:\n");
    }

    for (int i = 0; i < count; i++) {
        dec_to_bin_unsigned((unsigned long long)digits[i], 4, nibble);
        if (show_steps) {
            printf("      Cifra %d -> %s\n", digits[i], nibble);
        }
        strcat(out, nibble);
        if (i < count - 1) strcat(out, " ");
    }

    if (show_steps) {
        printf("  Pas 2: Concatenam grupurile de 4 biti:\n");
        printf("  Rezultat BCD: %s\n", out);
    }
    return 1;
}

/* 4. Reprezentare Exces-3 (XS-3) */
int to_Exces3(long long n, char *out, int show_steps) {
    if (n < 0) return 0;

    int digits[32];
    int count = extract_digits((unsigned long long)n, digits);
    char nibble[5];
    out[0] = '\0';

    if (show_steps) {
        printf("\n[Pasi Exces-3 (XS-3) pentru %lld]\n", n);
        printf("  Pas 1: Adunam 3 la fiecare cifra zecimala si convertim pe 4 biti:\n");
    }

    for (int i = 0; i < count; i++) {
        int shifted = digits[i] + 3;
        dec_to_bin_unsigned((unsigned long long)shifted, 4, nibble);
        if (show_steps) {
            printf("      Cifra %d -> %d + 3 = %d -> %s\n", digits[i], digits[i], shifted, nibble);
        }
        strcat(out, nibble);
        if (i < count - 1) strcat(out, " ");
    }

    if (show_steps) {
        printf("  Pas 2: Concatenam grupurile de 4 biti:\n");
        printf("  Rezultat Exces-3: %s\n", out);
    }
    return 1;
}

/* 5. Cod Gray */
int to_Gray(long long n, int bits, char *out, int show_steps) {
    if (n < 0 || (unsigned long long)n >= power_of_2(bits)) return 0;

    char bin[MAX_BITS + 1];
    dec_to_bin_unsigned((unsigned long long)n, bits, bin);

    if (show_steps) {
        printf("\n[Pasi Cod Gray pe %d biti pentru %lld]\n", bits, n);
        printf("  Pas 1: Convertim %lld in binar pe %d biti: %s\n", n, bits, bin);
        printf("  Pas 2: Primul bit (MSB) se copiaza direct: G[0] = B[0] = %c\n", bin[0]);
        printf("  Pas 3: Aplicam XOR intre bitii binari adiacenti (G[i] = B[i-1] XOR B[i]):\n");
    }

    out[0] = bin[0];
    for (int i = 1; i < bits; i++) {
        out[i] = (bin[i - 1] != bin[i]) ? '1' : '0';
        if (show_steps) {
            printf("      G[%d] = B[%d] (%c) XOR B[%d] (%c) = %c\n",
                   i, i - 1, bin[i - 1], i, bin[i], out[i]);
        }
    }
    out[bits] = '\0';

    if (show_steps) {
        printf("  Rezultat Cod Gray: %s\n", out);
    }
    return 1;
}

void print_menu(void) {
    printf("\n=== Convertor Reprezentari Numerice ===\n");
    printf("1. Complement fata de 1 (C1)\n");
    printf("2. Complement fata de 2 (C2)\n");
    printf("3. BCD (8421)\n");
    printf("4. Exces-3 (XS-3)\n");
    printf("5. Cod Gray\n");
    printf("6. Afiseaza TOATE reprezentarile\n");
    printf("0. Iesire\n");
    printf("Alege optiunea: ");
}

int main(void) {
    char input[MAX_STR];
    char result[MAX_STR];
    long long opt, num, bits = 8;

    while (1) {
        print_menu();
        if (scanf("%255s", input) != 1 || !parse_int(input, &opt)) {
            printf("Optiune invalida.\n");
            continue;
        }

        if (opt == 0) {
            printf("La revedere!\n");
            break;
        }

        if (opt < 1 || opt > 6) {
            printf("Optiune inexistenta.\n");
            continue;
        }

        printf("Introdu numarul intreg: ");
        if (scanf("%255s", input) != 1 || !parse_int(input, &num)) {
            printf("Numar invalid.\n");
            continue;
        }

        if (opt == 1 || opt == 2 || opt == 5 || opt == 6) {
            printf("Numar de biti (ex: 8, 16, 32): ");
            if (scanf("%255s", input) != 1 || !parse_int(input, &bits) || bits < 2 || bits > 32) {
                printf("Numar de biti invalid (alege intre 2 si 32).\n");
                continue;
            }
        }

        if (opt == 1 || opt == 6) {
            if (!to_C1(num, (int)bits, result, 1))
                printf("\n[C1] Depasire interval pentru %lld biti!\n", bits);
        }
        if (opt == 2 || opt == 6) {
            if (!to_C2(num, (int)bits, result, 1))
                printf("\n[C2] Depasire interval pentru %lld biti!\n", bits);
        }
        if (opt == 3 || opt == 6) {
            if (!to_BCD(num, result, 1))
                printf("\n[BCD] Disponibil doar pentru numere >= 0.\n");
        }
        if (opt == 4 || opt == 6) {
            if (!to_Exces3(num, result, 1))
                printf("\n[Exces-3] Disponibil doar pentru numere >= 0.\n");
        }
        if (opt == 5 || opt == 6) {
            if (!to_Gray(num, (int)bits, result, 1))
                printf("\n[Cod Gray] Disponibil doar pentru numere in [0, 2^%lld - 1].\n", bits);
        }
    }

    return 0;
}

git remote add origin https://github.com/andradasefania/reprezentari-numerice-bti.git
git branch -M main
git push -u origin main
