#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define NUM_RATES ((int)(sizeof(value) / sizeof(value[0])))
#define INITIAL_BALANCE 100.00

bool read_value(char message[], int* target) {
    char input[50];

    printf("%s: ", message);

    if (!fgets(input, sizeof(input), stdin)) {
        fprintf(stderr, "Error reading input.\n");
        return false;
    }

    input[strcspn(input, "\n")] = '\0';

    if (sscanf(input, "%d", target) != 1) {
        fprintf(stderr, "Invalid input format.\n");
        return false;
    }

    return true;
}

int main(void) {
    int i, low_rate, num_years, year;
    double value[5];

    if (!(read_value("Enter interest rate", &low_rate) &&
          read_value("Enter number of years", &num_years))) {
        return EXIT_FAILURE;
    }

    printf("\nYears");
    for (i = 0; i < NUM_RATES; i++) {
        printf("%6d%%", low_rate + i);
        value[i] = INITIAL_BALANCE;
    }
    printf("\n");

    for (year = 1; year <= num_years; year++) {
        printf("%3d    ", year);
        for (i = 0; i < NUM_RATES; i++) {
            value[i] += (low_rate + i) / 100.0 * value[i];
            printf("%7.2f", value[i]);
        }
        printf("\n");
    }

    return 0;
}
