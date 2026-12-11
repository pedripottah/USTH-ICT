#include <stdio.h>

int main() {
    int n;
    int sum_even;
    int sum_odd;
    printf("Enter a positive integer: ");
    scanf("%d", &n);

    for (int i = 1; i <= n; i++) {
        if (i % 2 == 0) {
            sum_even += i;
        }

        if (i % 2 != 0) {
            sum_odd += i;
        }
    }

    printf("Sum of even positive integers from 1 to %d: %d\n", n, sum_even);
    printf("Sum of odd positive integers from 1 to %d: %d\n", n, sum_odd);

    return 0;
}