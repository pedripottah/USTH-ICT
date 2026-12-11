#include <stdio.h>

int fx(float a, float b) {
    float calculated = 2.5*a;
    return calculated;
}

int gx(float a, float b) {
    float calculated2 = a*b;
    return calculated2;
}

int main() {
    float x, y;
    printf("Enter value for x: ");
    scanf("%f", &x);
    printf("Enter value for y: ");
    scanf("%f", &y);

    float result1 = fx(x, y);
    float result2 = gx(x, y);

    printf("\nResult of f(x) is %.2f\n", result1);
    printf("Result of f(x) is %.2f\n", result2);

    return 0;
}