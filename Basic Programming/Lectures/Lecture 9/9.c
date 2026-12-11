#include <stdio.h>

typedef struct {
    int id;
    char name[50];
    int age;
    float gpa;
} Student;

void print_student(const Student *s) {
    printf("%-5d %-20s %3d %5.2f\n", s->id, s->name, s->age, s->gpa); }

void print_student_ptr(const Student *s) {
    printf("%-5d %-20s %3d %5.2f\n", s->id, s->name, s->age, s->gpa);
}

int main() {
    Student s1 = {1, "Alice", 20, 3.5};
    Student s2 = {2, "Bob", 22, 3.8};
    Student arr[2] = {s1, s2};

    print_student_ptr(arr);
    print_student_ptr(arr+1);

}
