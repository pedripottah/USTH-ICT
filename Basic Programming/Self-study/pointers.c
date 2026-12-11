#include <stdio.h>

void birthday(int *age);

int main() {
    int age = 18;
    int *p_to_age = &age;

    // printf("Address: %p\n", &age);
    // printf("Address: %p\n", p_to_age);

    birthday(p_to_age); // or birthday(&age)
    printf("Age: %d\n", age);

    return 0;
}

void birthday(int *age) {
    (*age)++;
}