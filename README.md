# Student Management System (C)

This project is a **Student Management System** written in **C**, developed as part of the **Programming II** course.  
It was an individual project designed to practice modular programming, file handling, and dynamic memory management through the use of linked data structures.

The application allows users to add, update, delete, and search for students, while keeping all data persistent by saving it to a binary file between program runs.

---

## Project Overview

The program maintains a list of students using a **doubly linked list**.  
Each student record contains:
- The student’s name  
- A unique automatically generated ID  

All data is saved in a binary file, which is created automatically if it does not already exist.  
The system provides a simple console menu for performing basic operations, such as inserting a new student or printing the entire list.

---

## Features

- **Add new students** with an automatically generated unique ID  
- **Find students by ID** and display their information  
- **Update student details** directly from the menu  
- **Delete students** by their ID  
- **View all stored students**  
- **Persistent data storage:**  
  - The program reads existing student records from a binary file at startup  
  - It writes all updates back to the same file before exiting  
- **Error handling:** manages invalid input, memory allocation errors, and file operation failures gracefully  

---

## Core Logic

1. **Data Structure:**  
   The system uses a **doubly linked list** to store student records in memory.  
   Each node contains a `student` struct and pointers to the next and previous nodes.

2. **ID Generation:**  
   Each student receives a pseudo-random, likely unique ID generated via the `rand()` function (seeded with the current time).

3. **File Handling:**  
   When the program starts, it tries to load existing data from the specified binary file.  
   If the file does not exist, it creates a new one automatically.  
   When exiting, the program saves the entire list back into the same file.

4. **Menu Interface:**  
   Users interact through a simple text menu that allows them to perform operations such as:
   - Add a new student  
   - Find or update a student by ID  
   - Delete a student  
   - Print all students  
   - Exit (automatically saving data)

5. **Modular Design:**  
   The project is divided into three files for better structure:
   - `main.c` — handles user interaction and program flow  
   - `students.c` — contains all list manipulation and file operations  
   - `students.h` — defines data structures, enumerations, and function prototypes  

---

## Technologies Used

- **Language:** C  
- **Compiler:** GCC  
- **Data Structure:** Doubly Linked List  
- **File Format:** Binary (`.dat` or `.bin`)  
- **Development Environment:** Code::Blocks / Visual Studio Code / any C-compatible IDE  

---

## How to Run

1. Clone the repository:
   ```bash
   git clone https://github.com/mix05klad/student-management-c.git
2. Navigate to the project directory:
    ```bash
    cd student-management-c
3. Compile the program:
    ```bash
    gcc main.c students.c -o student_management
4. Run the executable:
    ```bash
    ./student_management students.dat
## What I Learned

Through this project, I gained hands-on experience in:
- Building and manipulating linked data structures

- Managing dynamic memory safely in C

- Reading from and writing to binary files

- Handling user input and validating data

- Organizing code across multiple source and header files

It was one of the most valuable exercises for understanding how data can persist between program runs and how to design simple yet functional management systems in C.