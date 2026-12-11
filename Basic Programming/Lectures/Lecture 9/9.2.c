#include <stdio.h>

typedef struct Student{
    int id;
    char name[50];
    int age;
    float gpa;
    struct Student *next;
} ;

typedef struct Student Student;

Student *append(Student *head, Student  *node) {
    node->next = NULL;
    if (!head) return node;
    Student *cur = head;
    while (cur->next) cur = cur->next;
    cur->next = node;
    return head;
}

void print_student(const Student *s) {
    printf("%-5d %-20s %3d %5.2f\n", s->id, s->name, s->age, s->gpa); }

void print_student_ptr(const Student *s) {
    printf("%-5d %-20s %3d %5.2f\n", s->id, s->name, s->age, s->gpa);
}

void print_student_list(const Student *head) {
    while (head) {
        print_student_ptr(head);
        head = head->next;
    }
}

int main() {
    Student s1 = {1, "Alice", 20, 3.5};
    Student s2 = {2, "Bob", 22, 3.8};
    Student arr[2] = {s1, s2};

    Student *head = NULL;
    head = append(head, &s1);
    head = append(head, &s2);
    print_student_list(head);

    print_student_ptr(arr);
    print_student_ptr(arr+1);

    return 0;
}
