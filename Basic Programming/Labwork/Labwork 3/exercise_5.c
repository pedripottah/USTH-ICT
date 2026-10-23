#include <stdio.h>

int main() {
    int n;
    int sum;
    int a = 0;
    int b = 1;

    printf("Enter an integer: ");
    scanf("%d", &n);

    printf("\nFibonnacci series up to %d:\n", n);

    printf("%d, %d", a, b);
    for (int i = 2; i < n; i++) {
        sum = a + b;
        printf(", %d", sum);
        a = b;
        b = sum;
    }
    printf("\n");

    return 0;
}