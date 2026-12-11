#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

/* =========================================================================
 * 1. ENUM DEFINITION
 * =========================================================================
 * An enum (enumeration) assigns meaningful names to integer values.
 * Here, Grade represents letter grades A through F.
 */
typedef enum {
    GRADE_A,
    GRADE_B,
    GRADE_C,
    GRADE_D,
    GRADE_E,
    GRADE_F,
    GRADE_INVALID
} Grade;

/* Helper function: Convert character ('A'-'F') to Grade enum */
Grade char_to_grade(char c) {
    switch (toupper((unsigned char)c)) {
        case 'A': return GRADE_A;
        case 'B': return GRADE_B;
        case 'C': return GRADE_C;
        case 'D': return GRADE_D;
        case 'E': return GRADE_E;
        case 'F': return GRADE_F;
        default:  return GRADE_INVALID;
    }
}

/* Helper function: Convert Grade enum to a displayable character */
char grade_to_char(Grade g) {
    switch (g) {
        case GRADE_A: return 'A';
        case GRADE_B: return 'B';
        case GRADE_C: return 'C';
        case GRADE_D: return 'D';
        case GRADE_E: return 'E';
        case GRADE_F: return 'F';
        default:      return '?';
    }
}

/* =========================================================================
 * 2. STRUCT DEFINITION (LINKED LIST NODE)
 * =========================================================================
 * Each Student node holds the student's data and a pointer to the next node.
 * - struct Student *next: Self-referential pointer for the linked list.
 */
typedef struct Student {
    int id;                 // Unique Student ID
    char name[50];          // Student Name (up to 49 chars + '\0')
    int age;                // Age in years
    Grade grade;            // Grade enum (A, B, C, D, E, F)
    struct Student *next;   // Pointer to the next student in the linked list
} Student;

/* =========================================================================
 * 3. HELPER INPUT FUNCTIONS
 * =========================================================================
 * Mixing scanf and fgets can leave leftover newline '\n' characters in stdin.
 * These helpers make console input reliable and clean.
 */

/* Flushes any remaining characters in the standard input buffer */
void clear_input_buffer(void) {
    int c;
    while ((c = getchar()) != '\n' && c != EOF) {
        /* Discard characters until newline or end-of-file */
    }
}

/* Safely reads a string from user input, removing the trailing '\n' */
void read_string(char *dest, int max_len) {
    if (fgets(dest, max_len, stdin) != NULL) {
        /* Remove trailing newline character if present */
        dest[strcspn(dest, "\r\n")] = '\0';
    }
}

/* =========================================================================
 * 4. LINKED LIST UTILITY FUNCTIONS
 * =========================================================================
 */

/* Creates a new Student node on the heap using malloc */
Student *create_student(int id, const char *name, int age, Grade grade) {
    Student *new_node = (Student *)malloc(sizeof(Student));
    if (new_node == NULL) {
        printf("Error: Memory allocation failed!\n");
        return NULL;
    }
    new_node->id = id;
    strncpy(new_node->name, name, sizeof(new_node->name) - 1);
    new_node->name[sizeof(new_node->name) - 1] = '\0'; // Guarantee null-termination
    new_node->age = age;
    new_node->grade = grade;
    new_node->next = NULL; // Initially points to nothing
    return new_node;
}

/* Checks if a student with the given ID already exists in the list */
Student *find_student_by_id(Student *head, int id) {
    Student *cur = head;
    while (cur != NULL) {
        if (cur->id == id) {
            return cur; // Found
        }
        cur = cur->next; // Move to next node
    }
    return NULL; // Not found
}

/* Frees all dynamically allocated memory in the linked list */
void free_list(Student **head_ref) {
    Student *cur = *head_ref;
    while (cur != NULL) {
        Student *temp = cur;
        cur = cur->next;
        free(temp); // Free memory for current node
    }
    *head_ref = NULL; // Reset head to NULL
}

/* Helper to swap the data of two Student nodes (used in sorting) */
void swap_student_data(Student *a, Student *b) {
    // Swap ID
    int temp_id = a->id;
    a->id = b->id;
    b->id = temp_id;

    // Swap Name
    char temp_name[50];
    strcpy(temp_name, a->name);
    strcpy(a->name, b->name);
    strcpy(b->name, temp_name);

    // Swap Age
    int temp_age = a->age;
    a->age = b->age;
    b->age = temp_age;

    // Swap Grade
    Grade temp_grade = a->grade;
    a->grade = b->grade;
    b->grade = temp_grade;
}

/* =========================================================================
 * 5. CORE FUNCTIONALITIES
 * =========================================================================
 */

/* 1. Add Student
 * Appends a new student to the end of the linked list.
 * We pass Student **head_ref (pointer to pointer) so we can update the head
 * pointer if the list was initially empty.
 */
void add_student(Student **head_ref) {
    int id;
    char name[50];
    int age;
    char grade_char;
    Grade grade;

    printf("\n--- 1. Add New Student ---\n");

    // Input & validate ID
    printf("Enter Student ID: ");
    if (scanf("%d", &id) != 1) {
        printf("Invalid input for ID!\n");
        clear_input_buffer();
        return;
    }
    clear_input_buffer();

    // Check if ID is unique
    if (find_student_by_id(*head_ref, id) != NULL) {
        printf("Error: Student with ID %d already exists!\n", id);
        return;
    }

    // Input Name (supports spaces, e.g. "John Doe")
    printf("Enter Student Name: ");
    read_string(name, sizeof(name));
    if (strlen(name) == 0) {
        printf("Name cannot be empty!\n");
        return;
    }

    // Input Age
    printf("Enter Student Age: ");
    if (scanf("%d", &age) != 1 || age <= 0) {
        printf("Invalid age! Age must be a positive integer.\n");
        clear_input_buffer();
        return;
    }
    clear_input_buffer();

    // Input Grade (A, B, C, D, E, F)
    while (1) {
        printf("Enter Grade (A, B, C, D, E, F): ");
        if (scanf(" %c", &grade_char) != 1) {
            clear_input_buffer();
            continue;
        }
        clear_input_buffer();

        grade = char_to_grade(grade_char);
        if (grade != GRADE_INVALID) {
            break; // Valid grade entered
        }
        printf("Invalid grade! Please enter one of [A, B, C, D, E, F].\n");
    }

    // Allocate new node
    Student *new_student = create_student(id, name, age, grade);
    if (new_student == NULL) {
        return;
    }

    // Insert at the end of the list
    if (*head_ref == NULL) {
        // List was empty, new student becomes the head
        *head_ref = new_student;
    } else {
        // Traverse to the last node
        Student *cur = *head_ref;
        while (cur->next != NULL) {
            cur = cur->next;
        }
        cur->next = new_student;
    }

    printf("Student added successfully!\n");
}

/* 2. Display Students
 * Traverses through the linked list and prints every student in tabular form.
 */
void display_students(const Student *head) {
    printf("\n--- 2. Student Records ---\n");
    if (head == NULL) {
        printf("No student records found.\n");
        return;
    }

    printf("%-8s %-25s %-6s %-6s\n", "ID", "Name", "Age", "Grade");
    printf("--------------------------------------------------\n");

    const Student *cur = head;
    int count = 0;
    while (cur != NULL) {
        printf("%-8d %-25s %-6d %-6c\n",
               cur->id,
               cur->name,
               cur->age,
               grade_to_char(cur->grade));
        cur = cur->next; // Advance pointer to next node
        count++;
    }
    printf("--------------------------------------------------\n");
    printf("Total students: %d\n", count);
}

/* 3. Search Student
 * Finds a student by ID and displays their details.
 */
void search_student(Student *head) {
    printf("\n--- 3. Search Student ---\n");
    if (head == NULL) {
        printf("The list is currently empty.\n");
        return;
    }

    int id;
    printf("Enter Student ID to search: ");
    if (scanf("%d", &id) != 1) {
        printf("Invalid input for ID!\n");
        clear_input_buffer();
        return;
    }
    clear_input_buffer();

    Student *found = find_student_by_id(head, id);
    if (found != NULL) {
        printf("\nStudent Found:\n");
        printf("----------------------------------------\n");
        printf("  ID   : %d\n", found->id);
        printf("  Name : %s\n", found->name);
        printf("  Age  : %d\n", found->age);
        printf("  Grade: %c\n", grade_to_char(found->grade));
        printf("----------------------------------------\n");
    } else {
        printf("Student with ID %d was not found.\n", id);
    }
}

/* 4. Delete Student
 * Searches for a student by ID, removes them from the linked list,
 * and frees the allocated memory.
 */
void delete_student(Student **head_ref) {
    printf("\n--- 4. Delete Student ---\n");
    if (*head_ref == NULL) {
        printf("The list is currently empty. Nothing to delete.\n");
        return;
    }

    int id;
    printf("Enter Student ID to delete: ");
    if (scanf("%d", &id) != 1) {
        printf("Invalid input for ID!\n");
        clear_input_buffer();
        return;
    }
    clear_input_buffer();

    Student *cur = *head_ref;
    Student *prev = NULL;

    // Traverse to locate the node to delete
    while (cur != NULL && cur->id != id) {
        prev = cur;
        cur = cur->next;
    }

    // Node not found
    if (cur == NULL) {
        printf("Student with ID %d was not found.\n", id);
        return;
    }

    // Node found: unhook it from the linked list
    if (prev == NULL) {
        // Deleting the head node
        *head_ref = cur->next;
    } else {
        // Deleting an intermediate or tail node
        prev->next = cur->next;
    }

    // Free the heap memory allocated for this node
    free(cur);
    printf("Student with ID %d deleted successfully.\n", id);
}

/* 5. Sort Students
 * Uses Bubble Sort on the linked list by swapping node data.
 * Offers sorting by: ID, Name, Age, or Grade.
 */
void sort_students(Student *head) {
    printf("\n--- 5. Sort Students ---\n");
    if (head == NULL || head->next == NULL) {
        printf("Not enough students to sort (0 or 1 student).\n");
        return;
    }

    printf("Choose sorting criteria:\n");
    printf("  1. Sort by ID (Ascending)\n");
    printf("  2. Sort by Name (Alphabetical A-Z)\n");
    printf("  3. Sort by Age (Ascending)\n");
    printf("  4. Sort by Grade (Ascending A->F)\n");
    printf("Enter option (1-4): ");

    int sort_choice;
    if (scanf("%d", &sort_choice) != 1) {
        printf("Invalid choice!\n");
        clear_input_buffer();
        return;
    }
    clear_input_buffer();

    if (sort_choice < 1 || sort_choice > 4) {
        printf("Invalid sorting option!\n");
        return;
    }

    // Bubble sort algorithm on linked list
    int swapped;
    Student *ptr1;
    Student *lptr = NULL; // Marks the sorted boundary

    do {
        swapped = 0;
        ptr1 = head;

        while (ptr1->next != lptr) {
            int should_swap = 0;

            switch (sort_choice) {
                case 1: // ID
                    if (ptr1->id > ptr1->next->id) should_swap = 1;
                    break;
                case 2: // Name
                    if (strcmp(ptr1->name, ptr1->next->name) > 0) should_swap = 1;
                    break;
                case 3: // Age
                    if (ptr1->age > ptr1->next->age) should_swap = 1;
                    break;
                case 4: // Grade (GRADE_A < GRADE_B < ... < GRADE_F)
                    if (ptr1->grade > ptr1->next->grade) should_swap = 1;
                    break;
            }

            if (should_swap) {
                swap_student_data(ptr1, ptr1->next);
                swapped = 1;
            }
            ptr1 = ptr1->next;
        }
        lptr = ptr1;
    } while (swapped);

    printf("Students sorted successfully!\n");
    display_students(head);
}

/* 6. Save to File (File IO)
 * Writes all student records to a text file in CSV format:
 * id,name,age,grade
 */
void save_to_file(const Student *head) {
    printf("\n--- 6. Save to File ---\n");
    if (head == NULL) {
        printf("Warning: The student list is empty. Saving will result in an empty file.\n");
    }

    char filename[100];
    printf("Enter filename to save (press Enter for 'students.txt'): ");
    read_string(filename, sizeof(filename));

    if (strlen(filename) == 0) {
        strcpy(filename, "students.txt");
    }

    // Open file in write mode ("w" creates a new file or overwrites existing)
    FILE *fp = fopen(filename, "w");
    if (fp == NULL) {
        perror("Error opening file for writing");
        return;
    }

    const Student *cur = head;
    int count = 0;
    while (cur != NULL) {
        // Write each record on a new line: ID,Name,Age,Grade
        fprintf(fp, "%d,%s,%d,%c\n",
                cur->id,
                cur->name,
                cur->age,
                grade_to_char(cur->grade));
        cur = cur->next;
        count++;
    }

    fclose(fp); // Always close open files to flush buffers
    printf("Successfully saved %d student record(s) to '%s'.\n", count, filename);
}

/* 7. Load from File (File IO)
 * Reads student records from a CSV file and reconstructs the linked list.
 */
void load_from_file(Student **head_ref) {
    printf("\n--- 7. Load from File ---\n");

    char filename[100];
    printf("Enter filename to load (press Enter for 'students.txt'): ");
    read_string(filename, sizeof(filename));

    if (strlen(filename) == 0) {
        strcpy(filename, "students.txt");
    }

    // Open file in read mode ("r")
    FILE *fp = fopen(filename, "r");
    if (fp == NULL) {
        printf("Error: Could not open file '%s' (file may not exist).\n", filename);
        return;
    }

    // If there are existing records, ask user before overwriting
    if (*head_ref != NULL) {
        char confirm;
        printf("Loading from file will replace current list. Continue? (y/n): ");
        if (scanf(" %c", &confirm) != 1 || tolower((unsigned char)confirm) != 'y') {
            printf("Load operation cancelled.\n");
            clear_input_buffer();
            fclose(fp);
            return;
        }
        clear_input_buffer();

        // Free the existing list from memory to prevent memory leaks
        free_list(head_ref);
    }

    char line[128];
    int count = 0;
    Student *tail = NULL;

    // Read the file line-by-line
    while (fgets(line, sizeof(line), fp) != NULL) {
        // Strip newline characters
        line[strcspn(line, "\r\n")] = '\0';

        // Skip blank lines
        if (strlen(line) == 0) continue;

        int id;
        char name[50];
        int age;
        char grade_char;

        // Parse line format: ID,Name,Age,Grade
        // %49[^,] reads up to 49 characters until a comma is encountered
        if (sscanf(line, "%d,%49[^,],%d,%c", &id, name, &age, &grade_char) == 4) {
            Grade grade = char_to_grade(grade_char);
            if (grade == GRADE_INVALID) {
                printf("Warning: Skipping line with invalid grade: %s\n", line);
                continue;
            }

            Student *new_student = create_student(id, name, age, grade);
            if (new_student == NULL) continue;

            // Append to list (using tail pointer for fast O(1) append)
            if (*head_ref == NULL) {
                *head_ref = new_student;
                tail = new_student;
            } else {
                tail->next = new_student;
                tail = new_student;
            }
            count++;
        } else {
            printf("Warning: Skipping malformed line: %s\n", line);
        }
    }

    fclose(fp); // Always close the file
    printf("Successfully loaded %d student record(s) from '%s'.\n", count, filename);
}

/* =========================================================================
 * 6. MAIN PROGRAM WITH LOOPING MENU
 * =========================================================================
 */
int main(void) {
    Student *head = NULL; // Head pointer of the singly linked list (starts empty)
    int choice = 0;

    printf("===================================================\n");
    printf("    Welcome to Student Record Management System    \n");
    printf("===================================================\n");

    while (1) {
        // Display Menu
        printf("\n========================================\n");
        printf("1. Add Student\n");
        printf("2. Display Students\n");
        printf("3. Search Student\n");
        printf("4. Delete Student\n");
        printf("5. Sort Students\n");
        printf("6. Save to File\n");
        printf("7. Load from File\n");
        printf("8. Exit\n");
        printf("========================================\n");
        printf("Enter your choice (1-8): ");

        if (scanf("%d", &choice) != 1) {
            printf("Invalid input! Please enter a number between 1 and 8.\n");
            clear_input_buffer();
            continue;
        }
        clear_input_buffer();

        switch (choice) {
            case 1:
                add_student(&head);
                break;
            case 2:
                display_students(head);
                break;
            case 3:
                search_student(head);
                break;
            case 4:
                delete_student(&head);
                break;
            case 5:
                sort_students(head);
                break;
            case 6:
                save_to_file(head);
                break;
            case 7:
                load_from_file(&head);
                break;
            case 8:
                printf("\nExiting program...\n");
                // Clean up all dynamically allocated memory before exiting
                free_list(&head);
                printf("All memory cleared. Goodbye!\n");
                return 0;
            default:
                printf("Invalid choice (%d)! Please select an option from 1 to 8.\n", choice);
                break;
        }
    }

    return 0;
}
