#include <stdio.h>
#include <stdlib.h>
#include "students.h"
#include <time.h>
#include <string.h>

// clear input buffer
void clearInputBuffer() {
    int c;
    while ((c = getchar()) != '\n' && c != EOF);
}

// user's choice execution
void executeChoice(int choice, list students_list, char *filename) {
    Result res;
    student new_student;
    unsigned long id;
    node student_node;

    switch (choice) {
        case 1: {
            // add new student
            getchar(); // Consume the newline character
            printf("Enter student's name: ");
            fgets(new_student.name, sizeof(new_student.name), stdin);
            // Remove the newline character from the end of the input
            new_student.name[strcspn(new_student.name, "\n")] = '\0';
            new_student.id = generateId();
            res = addStudent(new_student, students_list);
            if (isError(res)) {
                printf("Error adding student.\n");
            } else {
                printf("Student added successfully. ID assigned: %lu\n", new_student.id);
            }
            break;
        }
        case 2: {
            // find student by id
            printf("Enter student ID to search: ");
            if (scanf("%lu", &id) != 1) {
                printf("Invalid input. Please enter a numeric value.\n");
                clearInputBuffer();
                break;
            }
            res = findStudent(id, students_list, &new_student);
            if (isError(res)) {
                printf("Student with ID %lu not found.\n", id);
            } else {
                printf("Student found:\n");
                printStudent(new_student);
            }
            break;
        }
        case 3: {
            // update student details
            printf("Enter student ID to update: ");
            if (scanf("%lu", &id) != 1) {
                printf("Invalid input. Please enter a numeric value.\n");
                clearInputBuffer();
                break;
            }
            res = findStudentNode(id, students_list, &student_node);
            if (isError(res)) {
                printf("Student with ID %lu not found.\n", id);
            } else {
                getchar(); // Consume the newline character left in the input buffer
                printf("Enter new name for student: ");
                fgets(student_node->data.name, sizeof(student_node->data.name), stdin);
                // Remove the newline character from the end of the input
                student_node->data.name[strcspn(student_node->data.name, "\n")] = '\0';
                printf("Student details updated successfully.\n");
            }
            break;
        }
        case 4: {
            // delete student by id
            printf("Enter student ID to delete: ");
            if (scanf("%lu", &id) != 1) {
                printf("Invalid input. Please enter a numeric value.\n");
                clearInputBuffer();
                break;
            }
            res = deleteStudentById(id, students_list);
            if (isError(res)) {
                printf("Student with ID %lu not found.\n", id);
            } else {
                printf("Student deleted successfully.\n");
            }
            break;
        }
        case 5: {
            // print student details by id
            printf("Enter student ID to print details: ");
            if (scanf("%lu", &id) != 1) {
                printf("Invalid input. Please enter a numeric value.\n");
                clearInputBuffer();
                break;
            }
            res = findStudent(id, students_list, &new_student);
            if (isError(res)) {
                printf("Student with ID %lu not found.\n", id);
            } else {
                printf("Student details:\n");
                printStudent(new_student);
            }
            break;
        }
        case 6: {
            // print all student details
            printf("Printing all students:\n");
            printStudents(students_list);
            break;
        }
        case 7: {
            // exit program and save data (is necessary)
            res = save(filename, students_list);
            if (isError(res)) {
                printf("Error saving data to file.\n");
            } else {
                printf("Exiting program. Data saved successfully.\n");
            }
            break;
        }
        default: {
            printf("Invalid choice. Please try again.\n");
            break;
        }
    }
}


int main(int argc, char *argv[]) {
    
    if (argc != 2) {
        printf("You need to provide a filename!\n");
        exit(0);
    }

    char *filename = argv[1];

    srand((unsigned int)time(NULL)); // set random genarator seed
    list students_list; // initialize the list of students
    Result res = load(filename, &students_list); // load data from file

    if (isError(res)) {
        printf("Error loading data from file.\n");
        return 1; // Return error code
    }

    int choice;
    do {
        printMenu(); // display the menu
        if (scanf("%d", &choice) != 1) {
            printf("Invalid input. Please enter a numeric value.\n");
            clearInputBuffer(); // clear the input buffer
            continue; // restart the loop
        }
        executeChoice(choice, students_list, filename); // exevute user's choice
    } while (choice != 7); // continue until user chooses to exit

    // free the memory allocated for the list
    node current = students_list->head;
    while (current != NULL) {
        node temp = current;
        current = current->next;
        free(temp);
    }
    free(students_list);

    return 0;
}
