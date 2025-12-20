#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define N 10

int main(void) {
    char input[50];
    int i;
    int offset = 0;
    int bytes_read;
    int numbers[N];

    printf("Enter %d numbers: ", N);

    if (!fgets(input, sizeof(input), stdin)) {
        fprintf(stderr, "Error reading input.\n");
        return EXIT_FAILURE;
    }

    input[strcspn(input, "\n")] = '\0';

    for (i = 0; i < N; i++) {
        if (sscanf(input + offset, "%d%n", &numbers[i], &bytes_read) == 1) {
            offset += bytes_read;
        } else {
            fprintf(stderr, "Invalid input format.\n");
            return EXIT_FAILURE;
        }
    }

    printf("In reverse order:");
    for (i = N - 1; i >= 0; i--) {
        printf(" %d", numbers[i]);
    }
    printf("\n");

    return EXIT_SUCCESS;
}
