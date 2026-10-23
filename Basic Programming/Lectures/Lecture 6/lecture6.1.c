#include <stdio.h>

void main() {
    int var = 5;
    int* ptr = &var;
    printf("The address of the var is %d\n", ptr);
    printf("Value pointed by ptr: %d\n", *ptr); // operator to get the value referred by the pointer

    return 0;
}