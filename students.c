#include "students.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

// fuction that shows the menu of the program
void printMenu() {
    printf("\n========== Menu ==========\n");
    printf("1. Add a new student\n");
    printf("2. Find a student by ID\n");
    printf("3. Update student details\n");
    printf("4. Delete a student by ID\n");
    printf("5. Print student details by ID\n");
    printf("6. Print all students\n");
    printf("7. Exit\n");
    printf("===========================\n");
    printf("Enter your choice: ");
}

// struct node initialization
node initializeStudentNode(char name[], unsigned long id) {
    node newNode = (node)malloc(sizeof(struct nodeR));
    if (newNode != NULL) {
        strcpy(newNode->data.name, name);
        newNode->data.id = id;
        newNode->next = NULL;
        newNode->previous = NULL;
    }
    return newNode;
}

// student details print
void printStudent(student s) {
    printf("Name: %s\n", s.name);
    printf("ID: %lu\n", s.id);
    printf("----------------------------\n");
}

// print all students
void printStudents(list l) {
    if (l == NULL) {
        printf("List is empty.\n");
        return;
    }
    node current = l->head;
    printf("Student Information:\n");
    printf("----------------------------\n");
    while (current != NULL) {
        printStudent(current->data);
        current = current->next;
    }
}

// add student and organise nodes 
Result addStudent(student s, list l) {
    if (l == NULL) {
        return NON_INIT_LIST;
    }
    node newNode = initializeStudentNode(s.name, s.id);
    if (newNode == NULL) {
        return MALLOC_ERR;
    }
    if (l->head == NULL) {
        l->head = newNode;
        l->tail = newNode;
    } else {
        newNode->previous = l->tail;
        l->tail->next = newNode;
        l->tail = newNode;
    }
    return NO_ERR;
}

// find student node by id
Result findStudentNode(unsigned long id, list l, node* np) {
    if (l == NULL) {
        return NON_INIT_LIST;
    }
    *np = l->head;
    while (*np != NULL) {
        if ((*np)->data.id == id) {
            return NO_ERR;
        }
        *np = (*np)->next;
    }
    return SYNTAX_ERR;
}

// find student by id
Result findStudent(unsigned long id, list l, student* s) {
    node np;
    Result res = findStudentNode(id, l, &np);
    if (res == NO_ERR) {
        *s = np->data;
    }
    return res;
}

// delete student by id and organise nodes
Result deleteStudentById(unsigned long id, list l) {
    node np;
    Result res = findStudentNode(id, l, &np);
    if (res == NO_ERR) {
        if (np->previous == NULL) {
            l->head = np->next;
        } else {
            np->previous->next = np->next;
        }
        if (np->next == NULL) {
            l->tail = np->previous;
        } else {
            np->next->previous = np->previous;
        }
        free(np);
    }
    return res;
}

// update students details by id
Result updateStudent(student s, list l) {
    node np;
    Result res = findStudentNode(s.id, l, &np);
    if (res == NO_ERR) {
        strcpy(np->data.name, s.name);
    }
    return res;
}

// check for errors
int isError(Result res) {
    return res != NO_ERR;
}

// id generation
unsigned long generateId() {
    srand((unsigned int)time(NULL));
    return rand() % 10000 + 1; // number between 1-1000
}

// load data from a file
Result load(char *filename, list *l) {
    printf("Attempting to open file: %s\n", filename);
    // if file opens reguraly, continue
    FILE *file = fopen(filename, "rb");
    if (file == NULL) {
        printf("File not found. Creating a new file.\n");
        // if file disappears, create new one
        file = fopen(filename, "wb");
        if (file == NULL) {
            // if file fail to create
            return F_READ_ERR;
        }
        // file created, close it an return list
        fclose(file);
        *l = (list)malloc(sizeof(struct listR));
        if (*l == NULL) {
            return MALLOC_ERR;
        }
        (*l)->head = NULL;
        (*l)->tail = NULL;
        return NO_ERR;
    }

    // memory allocation for the list
    *l = (list)malloc(sizeof(struct listR));
    if (*l == NULL) {
        fclose(file);
        return MALLOC_ERR;
    }

    // initialize the list
    (*l)->head = NULL;
    (*l)->tail = NULL;

    student temp_student;

    // read each student from the file and add it to the list
    while (fread(&temp_student, sizeof(student), 1, file)) {
        Result add_result = addStudent(temp_student, *l);
        if (add_result != NO_ERR) {
            fclose(file);
            return add_result; 
        }
    }

    // check for EOF or read error
    if (!feof(file)) {
        fclose(file);
        return F_READ_ERR;
    }

    fclose(file);
    return NO_ERR;
}

// Function to save data to a file
Result save(char *filename, list l) {
    FILE *file = fopen(filename, "wb");
    if (file == NULL) {
        // if file cannot be created or opened
        return F_WRITE_ERR;
    }

    // Traverse the list and write each student to the file
    node current = l->head;
    while (current != NULL) {
        fwrite(&(current->data), sizeof(student), 1, file);
        current = current->next;
    }

    fclose(file);
    return NO_ERR;
     
}



