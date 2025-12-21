#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

int main(void) {
    char input[50];
    long number;
    short digit;
    bool digit_seen[10] = {false};

    printf("Enter a number: ");

    if (!fgets(input, sizeof(input), stdin)) {
        fprintf(stderr, "Error reading input.\n");
        return EXIT_FAILURE;
    }

    input[strcspn(input, "\n")] = '\0';

    if (sscanf(input, "%ld", &number) != 1) {
        fprintf(stderr, "Invalid input format.\n");
        return EXIT_FAILURE;
    }

    while (number > 0) {
        digit = number % 10;

        if (digit_seen[digit])
            break;

        digit_seen[digit] = true;

        number /= 10;
    }

    if (number > 0)
        printf("Repeated number\n");
    else
        printf("No repeated number\n");

    return EXIT_SUCCESS;
}
