#include <stdio.h>

int main() {
    int n;
    printf("Enter number of elements you want: ");
    int A[100];
    scanf("%d", &n);

    for (int i = 0; i < n; i++) {
        printf("Enter number for A[%d]: ", i);
        scanf("%d", &A[i]);
    }

    int sum;

    for (int i = 0; i < n; i++) {
        sum += A[i];
    }

    printf("Sum of all elements = %d\n", sum);

    return 0;
}