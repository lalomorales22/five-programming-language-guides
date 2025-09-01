/*
 * C Programming Study Guide - Comprehensive Learning Resource
 * Author: Student Learning C Programming
 * Purpose: Understanding fundamental C concepts through practical examples
 * 
 * This file demonstrates core C programming concepts with examples and
 * professional vocabulary that C programmers use in their daily work.
 */

#include <stdio.h>      // Standard I/O library - "we include stdio for printf and scanf"
#include <stdlib.h>     // Standard library - "stdlib gives us malloc, free, and exit functions"
#include <string.h>     // String manipulation - "string.h provides string handling functions"

// ==============================================================================
// SECTION 1: PROGRAMMING PARADIGMS AND LANGUAGE FUNDAMENTALS
// ==============================================================================

/*
 * C follows the IMPERATIVE PARADIGM:
 * - We give the computer a sequence of commands to execute
 * - Programs consist of statements that change program state
 * - "C is a procedural language where we tell the computer HOW to do something"
 */

/*
 * COMPILATION PROCESS VOCABULARY:
 * - Source code: What we write in .c files
 * - Preprocessing: Macro expansion, header inclusion
 * - Compilation: Converting source to assembly/object code
 * - Linking: Combining object files into executable
 * - "We compile our source code into machine code that the CPU can execute"
 */

// ==============================================================================
// SECTION 2: TYPE SYSTEM AND DATA TYPES
// ==============================================================================

/*
 * C has STATIC TYPING and WEAK TYPE SAFETY:
 * - Static: Types are checked at compile time
 * - Weak: Allows implicit type conversions that might lose data
 * - "C lets you cast between types, but you need to be careful about data loss"
 */

// PRIMITIVE DATA TYPES - "These are the built-in types that C provides"
int integer_value = 42;           // "int stores whole numbers, typically 4 bytes"
float floating_point = 3.14f;    // "float is single-precision decimal, 4 bytes"
double precise_decimal = 3.14159; // "double is double-precision, usually 8 bytes"
char single_character = 'A';      // "char stores a single character, 1 byte"

// TYPE MODIFIERS - "We use these to modify the range and size of basic types"
unsigned int positive_only = 100; // "unsigned means no negative values allowed"
long long big_integer = 9223372036854775807LL; // "long long for very large integers"
const int CONSTANT_VALUE = 100;   // "const means this value cannot be modified"

// ==============================================================================
// SECTION 3: ARRAYS AND MEMORY LAYOUT
// ==============================================================================

/*
 * ARRAYS IN C:
 * - Arrays are contiguous blocks of memory
 * - "An array is just a pointer to the first element"
 * - Zero-indexed: first element is at index 0
 */

void demonstrate_arrays() {
    // One-dimensional array - "a simple array of integers"
    int numbers[5] = {10, 20, 30, 40, 50};
    
    // "We access array elements using square bracket notation"
    printf("First element: %d\n", numbers[0]);
    printf("Array size: %zu bytes\n", sizeof(numbers));
    
    // MULTIDIMENSIONAL ARRAYS - "arrays of arrays, stored row-major"
    int matrix[3][3] = {
        {1, 2, 3},
        {4, 5, 6},
        {7, 8, 9}
    };
    
    // "We use nested loops to iterate through 2D arrays"
    printf("Matrix elements:\n");
    for(int i = 0; i < 3; i++) {
        for(int j = 0; j < 3; j++) {
            printf("%d ", matrix[i][j]);
        }
        printf("\n");
    }
}

// ==============================================================================
// SECTION 4: POINTERS - "THE HEART OF C PROGRAMMING"
// ==============================================================================

/*
 * POINTERS store memory addresses
 * - "A pointer is a variable that holds the address of another variable"
 * - & is the "address-of" operator
 * - * is the "dereference" operator
 */

void demonstrate_pointers() {
    int value = 100;
    int *ptr = &value;  // "ptr points to the address of value"
    
    printf("Value: %d\n", value);
    printf("Address of value: %p\n", (void*)&value);
    printf("Pointer holds: %p\n", (void*)ptr);
    printf("Dereferenced pointer: %d\n", *ptr);
    
    // "We can modify the original variable through the pointer"
    *ptr = 200;
    printf("After modifying through pointer, value is: %d\n", value);
    
    // POINTER ARITHMETIC - "pointers can be incremented to move through memory"
    int array[3] = {10, 20, 30};
    int *array_ptr = array;  // "array name is actually a pointer to first element"
    
    printf("Array traversal using pointer arithmetic:\n");
    for(int i = 0; i < 3; i++) {
        printf("Element %d: %d\n", i, *(array_ptr + i));
    }
}

// ==============================================================================
// SECTION 5: STRINGS IN C
// ==============================================================================

/*
 * C-STYLE STRINGS:
 * - Arrays of characters terminated by null character '\0'
 * - "Strings in C are just character arrays with a null terminator"
 * - String literals are stored in read-only memory
 */

void demonstrate_strings() {
    // STRING LITERALS - "these are stored in the program's data segment"
    char *string_literal = "Hello, World!";  // "points to read-only memory"
    
    // CHARACTER ARRAYS - "we can modify these"
    char modifiable_string[] = "Hello, C!";
    
    printf("String literal: %s\n", string_literal);
    printf("Modifiable string: %s\n", modifiable_string);
    printf("String length: %zu\n", strlen(modifiable_string));
    
    // "We can modify character arrays but not string literals"
    modifiable_string[7] = 'C';
    modifiable_string[8] = '!';
    printf("After modification: %s\n", modifiable_string);
    
    // STRING MANIPULATION - "using string.h functions"
    char destination[50];
    strcpy(destination, "Programming in ");  // "copy string to destination"
    strcat(destination, "C language");       // "concatenate strings"
    printf("Concatenated string: %s\n", destination);
}

// ==============================================================================
// SECTION 6: USER-DEFINED TYPES
// ==============================================================================

// ENUMERATIONS - "named integer constants for better readability"
typedef enum {
    MONDAY = 1,      // "we can assign specific values to enum members"
    TUESDAY,         // "subsequent members auto-increment"
    WEDNESDAY,
    THURSDAY,
    FRIDAY,
    SATURDAY,
    SUNDAY
} Weekday;

// STRUCTURES - "user-defined types that group related data"
typedef struct {
    char name[50];           // "fixed-size character array for the name"
    int age;                 // "integer field for age"
    float height;            // "floating-point field for height"
    Weekday favorite_day;    // "enum field using our custom type"
} Person;

// "We can have structures that contain pointers to the same structure type"
typedef struct Node {
    int data;               // "payload data"
    struct Node *next;      // "pointer to next node - enables linked lists"
} Node;

void demonstrate_user_types() {
    // "We initialize a struct using designated initializers or in order"
    Person student = {
        .name = "Alice Johnson",
        .age = 20,
        .height = 5.6f,
        .favorite_day = FRIDAY
    };
    
    printf("Student Information:\n");
    printf("Name: %s\n", student.name);
    printf("Age: %d\n", student.age);
    printf("Height: %.1f feet\n", student.height);
    printf("Favorite day: %d\n", student.favorite_day);
    
    // "We access struct members using the dot operator"
    student.age++; // "increment age by 1"
    printf("After birthday, age is: %d\n", student.age);
}

// ==============================================================================
// SECTION 7: DYNAMIC MEMORY ALLOCATION
// ==============================================================================

/*
 * MEMORY MANAGEMENT:
 * - malloc(): "allocates memory on the heap"
 * - free(): "releases previously allocated memory"
 * - "Always free what you malloc to prevent memory leaks"
 */

Node* create_linked_list() {
    // "We create the head node dynamically"
    Node *head = (Node*)malloc(sizeof(Node));
    if (head == NULL) {
        printf("Memory allocation failed!\n");
        return NULL;
    }
    
    head->data = 10;
    head->next = NULL;
    
    // "Add a second node to demonstrate linking"
    Node *second = (Node*)malloc(sizeof(Node));
    if (second == NULL) {
        free(head); // "clean up already allocated memory"
        return NULL;
    }
    
    second->data = 20;
    second->next = NULL;
    head->next = second; // "link the nodes together"
    
    return head;
}

void print_linked_list(Node *head) {
    Node *current = head; // "use a temporary pointer to traverse"
    printf("Linked list contents: ");
    
    // "traverse the list until we hit NULL"
    while (current != NULL) {
        printf("%d ", current->data);
        current = current->next; // "move to the next node"
    }
    printf("\n");
}

void free_linked_list(Node *head) {
    Node *current = head;
    Node *next_node;
    
    // "free each node to prevent memory leaks"
    while (current != NULL) {
        next_node = current->next; // "save next before freeing current"
        free(current);
        current = next_node;
    }
}

// ==============================================================================
// SECTION 8: FUNCTION PARAMETERS AND PASSING MECHANISMS
// ==============================================================================

/*
 * PARAMETER PASSING IN C:
 * - Pass by value: "function gets a copy of the argument"
 * - Pass by reference: "function gets the address, can modify original"
 */

void pass_by_value_demo(int value) {
    value = 999; // "this only modifies the local copy"
    printf("Inside function, value is: %d\n", value);
}

void pass_by_reference_demo(int *value_ptr) {
    *value_ptr = 999; // "this modifies the original variable"
    printf("Inside function, dereferenced value is: %d\n", *value_ptr);
}

void demonstrate_parameter_passing() {
    int original = 42;
    
    printf("Original value: %d\n", original);
    
    // "pass by value - original won't change"
    pass_by_value_demo(original);
    printf("After pass by value, original is: %d\n", original);
    
    // "pass by reference - original will change"
    pass_by_reference_demo(&original);
    printf("After pass by reference, original is: %d\n", original);
}

// ==============================================================================
// SECTION 9: FILE I/O OPERATIONS
// ==============================================================================

/*
 * FILE I/O in C:
 * - fopen(): "opens a file and returns a FILE pointer"
 * - fclose(): "closes the file and flushes buffers"
 * - fprintf(), fscanf(): "formatted I/O to files"
 * - fread(), fwrite(): "binary I/O operations"
 */

void demonstrate_file_io() {
    FILE *file_ptr; // "FILE pointer for file operations"
    
    // "open file for writing - creates if doesn't exist"
    file_ptr = fopen("sample.txt", "w");
    if (file_ptr == NULL) {
        printf("Could not open file for writing\n");
        return;
    }
    
    // "write formatted data to the file"
    fprintf(file_ptr, "This is a sample text file.\n");
    fprintf(file_ptr, "Line number: %d\n", 2);
    fprintf(file_ptr, "Float value: %.2f\n", 3.14159);
    
    fclose(file_ptr); // "always close files when done"
    
    // "open the same file for reading"
    file_ptr = fopen("sample.txt", "r");
    if (file_ptr == NULL) {
        printf("Could not open file for reading\n");
        return;
    }
    
    char buffer[256];
    printf("File contents:\n");
    
    // "read line by line until end of file"
    while (fgets(buffer, sizeof(buffer), file_ptr) != NULL) {
        printf("%s", buffer);
    }
    
    fclose(file_ptr); // "close the file"
}

// ==============================================================================
// SECTION 10: PREPROCESSOR DIRECTIVES AND MACROS
// ==============================================================================

// MACRO DEFINITIONS - "these are replaced by the preprocessor before compilation"
#define MAX_SIZE 100        // "simple constant replacement"
#define SQUARE(x) ((x) * (x))  // "function-like macro - be careful with side effects"
#define DEBUG_PRINT(x) printf("Debug: %s = %d\n", #x, x)  // "stringify operator"

// CONDITIONAL COMPILATION
#ifdef DEBUG
    #define LOG(msg) printf("LOG: %s\n", msg)
#else
    #define LOG(msg) // "empty macro - no output in release builds"
#endif

void demonstrate_macros() {
    int array[MAX_SIZE]; // "MAX_SIZE is replaced with 100"
    int value = 5;
    
    printf("Square of %d is %d\n", value, SQUARE(value));
    DEBUG_PRINT(value); // "demonstrates stringification"
    
    LOG("This is a log message"); // "conditional compilation demo"
}

// ==============================================================================
// MAIN FUNCTION - PROGRAM ENTRY POINT
// ==============================================================================

int main() {
    printf("=== C Programming Study Guide ===\n\n");
    
    // "call each demonstration function to show the concepts"
    printf("1. Arrays and Memory Layout:\n");
    demonstrate_arrays();
    printf("\n");
    
    printf("2. Pointers and Memory Addresses:\n");
    demonstrate_pointers();
    printf("\n");
    
    printf("3. String Handling:\n");
    demonstrate_strings();
    printf("\n");
    
    printf("4. User-Defined Types:\n");
    demonstrate_user_types();
    printf("\n");
    
    printf("5. Parameter Passing:\n");
    demonstrate_parameter_passing();
    printf("\n");
    
    printf("6. Dynamic Memory and Linked Lists:\n");
    Node *list = create_linked_list();
    if (list != NULL) {
        print_linked_list(list);
        free_linked_list(list);
    }
    printf("\n");
    
    printf("7. File I/O Operations:\n");
    demonstrate_file_io();
    printf("\n");
    
    printf("8. Preprocessor Macros:\n");
    demonstrate_macros();
    printf("\n");
    
    printf("=== Study Guide Complete! ===\n");
    
    return 0; // "return 0 indicates successful program termination"
}

// ==============================================================================
// PROGRAMMING VOCABULARY GLOSSARY
// ==============================================================================

/*
 * COMMON C PROGRAMMER VOCABULARY:
 * 
 * - "Declare a variable" - Define a variable with its type
 * - "Initialize" - Give a variable its first value
 * - "Dereference a pointer" - Access the value at the memory address
 * - "Pass by reference" - Pass the address of a variable to a function
 * - "Memory leak" - Allocated memory that's never freed
 * - "Segmentation fault" - Accessing memory you don't own
 * - "Buffer overflow" - Writing past the end of an array
 * - "Null pointer" - Pointer that doesn't point to valid memory
 * - "Compile-time" - When the code is being converted to machine code
 * - "Runtime" - When the program is actually executing
 * - "Stack" - Memory for local variables and function calls
 * - "Heap" - Memory pool for dynamic allocation
 * - "Undefined behavior" - Code that might work but isn't guaranteed
 * - "Implementation defined" - Behavior that varies by compiler/system
 * - "Portable code" - Code that works across different systems
 * - "Type casting" - Converting one type to another
 * - "Function prototype" - Declaration of a function's interface
 * - "Scope" - Where in the code a variable can be accessed
 * - "Lifetime" - How long a variable exists in memory
 * - "Linkage" - How symbols are connected across compilation units
 */