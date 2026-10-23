#include <stdio.h>

int main() {
    int input;
    int digit;
    int product = 1;

    printf("Enter an integer: ");
    scanf("%d", &input);

    while (input > 0) {
        digit = input % 10;
        product *= digit;
        input = input/10;
    }

    printf("Sum of the products of digits is: %d\n", product);

    return 0;
}