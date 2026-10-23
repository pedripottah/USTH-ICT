#include <stdio.h>

int main()
{
    int input;
    printf("Enter number: ");
    scanf("%d", &input);
    
    for (int i = 1; i <= input; i++) {
        if ((input % i == 0) && (input > 1)) {
            printf("For %d, it is divisible by %d\n", input, i);
        }
    }
    
    return 0;
}