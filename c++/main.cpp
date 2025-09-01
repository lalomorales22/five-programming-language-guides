/*
 * C++ Programming Study Guide - Modern Programming Concepts
 * Author: Student Learning C++ Programming
 * Purpose: Understanding C++ improvements and OOP concepts vs C
 * 
 * This file demonstrates how C++ extends C with object-oriented programming,
 * better type safety, and modern features that make programming safer and easier.
 */

#include <iostream>     // "iostream gives us cin, cout for I/O streams"
#include <vector>       // "vector is a dynamic array - much safer than C arrays"
#include <string>       // "std::string is way better than C-style char arrays"
#include <memory>       // "smart pointers help prevent memory leaks"
#include <fstream>      // "file streams for object-oriented file I/O"
#include <algorithm>    // "STL algorithms - functional programming features"
#include <map>          // "associative containers - key-value pairs"
#include <exception>    // "exception handling - much better than C error codes"

// ==============================================================================
// SECTION 1: C++ IMPROVEMENTS OVER C
// ==============================================================================

/*
 * C++ PARADIGMS:
 * - Object-Oriented Programming (OOP): classes, inheritance, polymorphism
 * - Generic Programming: templates for type-safe reusable code
 * - Functional Programming: lambdas, STL algorithms
 * - "C++ is a multi-paradigm language - you can write C-style code but also use OOP"
 */

/*
 * KEY C++ IMPROVEMENTS:
 * - Type safety: stricter type checking than C
 * - References: safer alternative to pointers
 * - Function overloading: same function name, different parameters
 * - Default parameters: functions can have optional arguments
 * - Namespaces: prevent name collisions
 * - Exception handling: better error handling than return codes
 */

// NAMESPACES - "organize code and prevent name conflicts"
namespace StudyGuide {
    const int MAGIC_NUMBER = 42;
    
    // "we can have functions with the same name in different namespaces"
    void print_message() {
        std::cout << "Hello from StudyGuide namespace!\n";
    }
}

// ==============================================================================
// SECTION 2: MODERN TYPE SYSTEM AND VARIABLES
// ==============================================================================

void demonstrate_modern_types() {
    // C++ STRINGS - "std::string is much safer than char arrays"
    std::string cpp_string = "This is a C++ string";
    std::string another_string("Constructor syntax");
    
    // "strings have methods and operators - much easier to use"
    std::cout << "String: " << cpp_string << std::endl;
    std::cout << "Length: " << cpp_string.length() << " characters\n";
    std::cout << "First char: " << cpp_string[0] << std::endl;
    
    // STRING CONCATENATION - "just use + operator, no strcpy needed"
    std::string combined = cpp_string + " " + another_string;
    std::cout << "Combined: " << combined << std::endl;
    
    // AUTO KEYWORD - "compiler deduces the type for us"
    auto auto_int = 100;        // "compiler knows this is int"
    auto auto_double = 3.14;    // "compiler knows this is double"
    auto auto_string = std::string("Auto string");  // "explicit type"
    
    std::cout << "Auto variables work great: " << auto_int << ", " 
              << auto_double << ", " << auto_string << std::endl;
    
    // REFERENCES - "aliases to existing variables, safer than pointers"
    int value = 50;
    int& value_ref = value;     // "reference must be initialized"
    
    std::cout << "Original value: " << value << std::endl;
    value_ref = 100;            // "modifying through reference"
    std::cout << "After ref modification: " << value << std::endl;
}

// ==============================================================================
// SECTION 3: FUNCTION IMPROVEMENTS
// ==============================================================================

// FUNCTION OVERLOADING - "same name, different parameters"
void print_value(int val) {
    std::cout << "Integer: " << val << std::endl;
}

void print_value(double val) {
    std::cout << "Double: " << val << std::endl;
}

void print_value(const std::string& val) {  // "const reference for efficiency"
    std::cout << "String: " << val << std::endl;
}

// DEFAULT PARAMETERS - "functions can have optional arguments"
void greet_user(const std::string& name, const std::string& greeting = "Hello") {
    std::cout << greeting << ", " << name << "!" << std::endl;
}

// INLINE FUNCTIONS - "hint to compiler for performance optimization"
inline int square(int x) {
    return x * x;  // "simple functions can be inlined for speed"
}

void demonstrate_functions() {
    std::cout << "=== Function Overloading Demo ===" << std::endl;
    
    // "compiler chooses the right function based on argument type"
    print_value(42);
    print_value(3.14159);
    print_value(std::string("C++ rocks!"));
    
    std::cout << "\n=== Default Parameters Demo ===" << std::endl;
    greet_user("Alice");                    // "uses default greeting"
    greet_user("Bob", "Welcome");          // "uses custom greeting"
    
    std::cout << "Square of 7: " << square(7) << std::endl;
}

// ==============================================================================
// SECTION 4: CLASSES AND OBJECT-ORIENTED PROGRAMMING
// ==============================================================================

/*
 * CLASSES vs STRUCTS in C:
 * - Classes encapsulate data and behavior together
 * - Access control: private, protected, public
 * - Constructors and destructors for resource management
 * - "A class is a blueprint for creating objects"
 */

class Student {
private:  // "private members can only be accessed within the class"
    std::string name;
    int age;
    std::vector<int> grades;  // "dynamic array - grows as needed"
    
public:  // "public members can be accessed from outside the class"
    // CONSTRUCTOR - "special method called when object is created"
    Student(const std::string& student_name, int student_age) 
        : name(student_name), age(student_age) {  // "member initialization list"
        std::cout << "Student " << name << " created!" << std::endl;
    }
    
    // DESTRUCTOR - "called when object is destroyed"
    ~Student() {
        std::cout << "Student " << name << " destroyed!" << std::endl;
    }
    
    // GETTER METHODS - "provide controlled access to private data"
    std::string get_name() const { return name; }  // "const means won't modify object"
    int get_age() const { return age; }
    
    // SETTER METHODS - "provide controlled modification of private data"
    void set_age(int new_age) {
        if (new_age > 0 && new_age < 150) {  // "validation logic"
            age = new_age;
        }
    }
    
    // METHOD TO ADD GRADES
    void add_grade(int grade) {
        if (grade >= 0 && grade <= 100) {
            grades.push_back(grade);  // "vector automatically grows"
        }
    }
    
    // METHOD TO CALCULATE AVERAGE
    double calculate_average() const {
        if (grades.empty()) return 0.0;
        
        int sum = 0;
        for (int grade : grades) {  // "range-based for loop - C++11 feature"
            sum += grade;
        }
        return static_cast<double>(sum) / grades.size();
    }
    
    // OPERATOR OVERLOADING - "define how operators work with our class"
    friend std::ostream& operator<<(std::ostream& os, const Student& student) {
        os << "Student: " << student.name << " (Age: " << student.age << ")";
        return os;
    }
};

// INHERITANCE - "create new classes based on existing ones"
class GraduateStudent : public Student {  // "public inheritance"
private:
    std::string thesis_topic;
    
public:
    // "constructor calls parent constructor"
    GraduateStudent(const std::string& name, int age, const std::string& topic)
        : Student(name, age), thesis_topic(topic) {
        std::cout << "Graduate student specialization added!" << std::endl;
    }
    
    std::string get_thesis_topic() const { return thesis_topic; }
    
    // METHOD OVERRIDING - "provide specialized implementation"
    void display_info() const {
        std::cout << *this << std::endl;  // "use inherited operator<<"
        std::cout << "Thesis topic: " << thesis_topic << std::endl;
    }
};

void demonstrate_classes() {
    std::cout << "=== Object-Oriented Programming Demo ===" << std::endl;
    
    // "create objects on the stack - automatic memory management"
    Student alice("Alice Johnson", 20);
    alice.add_grade(85);
    alice.add_grade(92);
    alice.add_grade(78);
    
    std::cout << alice << std::endl;  // "using our custom operator<<"
    std::cout << "Average grade: " << alice.calculate_average() << std::endl;
    
    // "inheritance in action"
    GraduateStudent bob("Bob Smith", 24, "Machine Learning Algorithms");
    bob.add_grade(95);
    bob.add_grade(88);
    bob.display_info();
    
    std::cout << "Bob's average: " << bob.calculate_average() << std::endl;
}

// ==============================================================================
// SECTION 5: CONTAINERS AND STL (STANDARD TEMPLATE LIBRARY)
// ==============================================================================

/*
 * STL CONTAINERS:
 * - vector: dynamic array (replaces C arrays)
 * - string: dynamic string (replaces char arrays)
 * - map: key-value pairs (like a dictionary)
 * - "STL containers are much safer and easier than C arrays"
 */

void demonstrate_containers() {
    std::cout << "=== STL Containers Demo ===" << std::endl;
    
    // VECTOR - "dynamic array that grows automatically"
    std::vector<int> numbers = {10, 20, 30, 40, 50};
    
    std::cout << "Vector contents: ";
    for (const auto& num : numbers) {  // "range-based for with auto"
        std::cout << num << " ";
    }
    std::cout << std::endl;
    
    // "vectors can grow and shrink"
    numbers.push_back(60);
    numbers.push_back(70);
    std::cout << "After adding elements: size = " << numbers.size() << std::endl;
    
    // MAP - "associative container for key-value pairs"
    std::map<std::string, int> student_ages;
    student_ages["Alice"] = 20;
    student_ages["Bob"] = 22;
    student_ages["Charlie"] = 19;
    
    std::cout << "\nStudent ages:" << std::endl;
    for (const auto& pair : student_ages) {  // "auto deduces the pair type"
        std::cout << pair.first << " is " << pair.second << " years old" << std::endl;
    }
    
    // ALGORITHMS - "powerful functions that work with containers"
    std::vector<int> to_sort = {64, 34, 25, 12, 22, 11, 90};
    
    std::cout << "\nBefore sorting: ";
    for (int n : to_sort) std::cout << n << " ";
    std::cout << std::endl;
    
    std::sort(to_sort.begin(), to_sort.end());  // "STL sort algorithm"
    
    std::cout << "After sorting: ";
    for (int n : to_sort) std::cout << n << " ";
    std::cout << std::endl;
}

// ==============================================================================
// SECTION 6: SMART POINTERS AND MEMORY MANAGEMENT
// ==============================================================================

/*
 * SMART POINTERS:
 * - unique_ptr: exclusive ownership, automatically deletes
 * - shared_ptr: shared ownership with reference counting
 * - "Smart pointers prevent memory leaks automatically"
 */

class Resource {
private:
    std::string name;
    
public:
    Resource(const std::string& resource_name) : name(resource_name) {
        std::cout << "Resource '" << name << "' acquired!" << std::endl;
    }
    
    ~Resource() {
        std::cout << "Resource '" << name << "' released!" << std::endl;
    }
    
    void use() const {
        std::cout << "Using resource: " << name << std::endl;
    }
};

void demonstrate_smart_pointers() {
    std::cout << "=== Smart Pointers Demo ===" << std::endl;
    
    {  // "create a scope block"
        // UNIQUE_PTR - "exclusive ownership"
        std::unique_ptr<Resource> resource1 = std::make_unique<Resource>("Database Connection");
        resource1->use();
        
        // "unique_ptr automatically deletes when it goes out of scope"
    }  // "resource1 is automatically destroyed here"
    
    std::cout << "\nAfter scope block - resource was automatically cleaned up!" << std::endl;
    
    // SHARED_PTR - "shared ownership with reference counting"
    std::shared_ptr<Resource> shared_resource = std::make_shared<Resource>("Network Socket");
    
    {
        std::shared_ptr<Resource> another_reference = shared_resource;
        std::cout << "Reference count: " << shared_resource.use_count() << std::endl;
        another_reference->use();
    }  // "one reference goes out of scope"
    
    std::cout << "Reference count after scope: " << shared_resource.use_count() << std::endl;
    shared_resource->use();
    
    // "shared_resource will be destroyed when this function ends"
}

// ==============================================================================
// SECTION 7: EXCEPTION HANDLING
// ==============================================================================

/*
 * EXCEPTION HANDLING:
 * - try/catch blocks instead of error return codes
 * - throw exceptions when errors occur
 * - "Exceptions make error handling much cleaner than C's approach"
 */

class MathException : public std::exception {
private:
    std::string message;
    
public:
    MathException(const std::string& msg) : message(msg) {}
    
    const char* what() const noexcept override {
        return message.c_str();
    }
};

double safe_divide(double a, double b) {
    if (b == 0.0) {
        throw MathException("Division by zero is not allowed!");
    }
    return a / b;
}

void demonstrate_exceptions() {
    std::cout << "=== Exception Handling Demo ===" << std::endl;
    
    try {
        double result1 = safe_divide(10.0, 2.0);
        std::cout << "10.0 / 2.0 = " << result1 << std::endl;
        
        double result2 = safe_divide(10.0, 0.0);  // "this will throw"
        std::cout << "This line won't execute" << std::endl;
        
    } catch (const MathException& e) {
        std::cout << "Caught math exception: " << e.what() << std::endl;
    } catch (const std::exception& e) {  // "catch any standard exception"
        std::cout << "Caught standard exception: " << e.what() << std::endl;
    }
    
    std::cout << "Program continues after exception handling!" << std::endl;
}

// ==============================================================================
// SECTION 8: TEMPLATES (GENERIC PROGRAMMING)
// ==============================================================================

/*
 * TEMPLATES:
 * - Write code that works with any type
 * - Compiler generates specific versions for each type used
 * - "Templates let us write generic, reusable code"
 */

template<typename T>
class GenericContainer {
private:
    std::vector<T> items;
    
public:
    void add(const T& item) {
        items.push_back(item);
    }
    
    T get(size_t index) const {
        if (index < items.size()) {
            return items[index];
        }
        throw std::out_of_range("Index out of range");
    }
    
    size_t size() const {
        return items.size();
    }
    
    // "template method to print all items"
    void print_all() const {
        std::cout << "Container contents: ";
        for (const auto& item : items) {
            std::cout << item << " ";
        }
        std::cout << std::endl;
    }
};

// FUNCTION TEMPLATE
template<typename T>
T find_maximum(const std::vector<T>& vec) {
    if (vec.empty()) {
        throw std::invalid_argument("Vector is empty");
    }
    
    T max_val = vec[0];
    for (const auto& val : vec) {
        if (val > max_val) {
            max_val = val;
        }
    }
    return max_val;
}

void demonstrate_templates() {
    std::cout << "=== Templates Demo ===" << std::endl;
    
    // "template class with integers"
    GenericContainer<int> int_container;
    int_container.add(10);
    int_container.add(20);
    int_container.add(30);
    int_container.print_all();
    
    // "same template class with strings"
    GenericContainer<std::string> string_container;
    string_container.add("Hello");
    string_container.add("World");
    string_container.add("Templates");
    string_container.print_all();
    
    // "template function works with different types"
    std::vector<int> numbers = {5, 2, 8, 1, 9};
    std::vector<std::string> words = {"apple", "zebra", "banana"};
    
    std::cout << "Max number: " << find_maximum(numbers) << std::endl;
    std::cout << "Max word: " << find_maximum(words) << std::endl;
}

// ==============================================================================
// SECTION 9: LAMBDA FUNCTIONS (C++11 FEATURE)
// ==============================================================================

/*
 * LAMBDA FUNCTIONS:
 * - Anonymous functions defined inline
 * - Great for STL algorithms and callbacks
 * - "Lambdas make functional programming style possible in C++"
 */

void demonstrate_lambdas() {
    std::cout << "=== Lambda Functions Demo ===" << std::endl;
    
    std::vector<int> numbers = {1, 2, 3, 4, 5, 6, 7, 8, 9, 10};
    
    // "lambda to find even numbers"
    auto is_even = [](int n) { return n % 2 == 0; };
    
    std::cout << "Original numbers: ";
    for (int n : numbers) std::cout << n << " ";
    std::cout << std::endl;
    
    // "use lambda with STL algorithm"
    std::vector<int> even_numbers;
    std::copy_if(numbers.begin(), numbers.end(), 
                 std::back_inserter(even_numbers), is_even);
    
    std::cout << "Even numbers: ";
    for (int n : even_numbers) std::cout << n << " ";
    std::cout << std::endl;
    
    // "lambda with capture - access variables from outer scope"
    int multiplier = 3;
    auto multiply_by = [multiplier](int n) { return n * multiplier; };
    
    std::vector<int> multiplied;
    std::transform(numbers.begin(), numbers.end(),
                   std::back_inserter(multiplied), multiply_by);
    
    std::cout << "Numbers multiplied by " << multiplier << ": ";
    for (int n : multiplied) std::cout << n << " ";
    std::cout << std::endl;
}

// ==============================================================================
// SECTION 10: FILE I/O WITH STREAMS
// ==============================================================================

/*
 * C++ FILE I/O:
 * - ifstream/ofstream objects instead of FILE pointers
 * - Object-oriented approach with RAII
 * - "Streams are safer and easier than C's FILE operations"
 */

void demonstrate_file_streams() {
    std::cout << "=== File Streams Demo ===" << std::endl;
    
    // WRITING TO FILE - "ofstream automatically closes file"
    {
        std::ofstream outfile("cpp_sample.txt");
        if (!outfile) {
            std::cout << "Could not create file!" << std::endl;
            return;
        }
        
        outfile << "This is a C++ file!" << std::endl;
        outfile << "Line number: " << 2 << std::endl;
        outfile << "Pi value: " << 3.14159 << std::endl;
        
        // "file automatically closes when outfile goes out of scope"
    }
    
    // READING FROM FILE
    std::ifstream infile("cpp_sample.txt");
    if (!infile) {
        std::cout << "Could not open file for reading!" << std::endl;
        return;
    }
    
    std::string line;
    std::cout << "File contents:" << std::endl;
    
    // "read line by line using getline"
    while (std::getline(infile, line)) {
        std::cout << line << std::endl;
    }
    
    // "file automatically closes when infile goes out of scope"
}

// ==============================================================================
// MAIN FUNCTION - PROGRAM ENTRY POINT
// ==============================================================================

int main() {
    std::cout << "=== C++ Programming Study Guide ===" << std::endl;
    std::cout << "Comparing C++ improvements over C\n" << std::endl;
    
    try {
        // "demonstrate each C++ concept"
        std::cout << "1. Modern Type System and Variables:\n";
        demonstrate_modern_types();
        std::cout << std::endl;
        
        std::cout << "2. Function Improvements:\n";
        demonstrate_functions();
        std::cout << std::endl;
        
        std::cout << "3. Object-Oriented Programming:\n";
        demonstrate_classes();
        std::cout << std::endl;
        
        std::cout << "4. STL Containers:\n";
        demonstrate_containers();
        std::cout << std::endl;
        
        std::cout << "5. Smart Pointers:\n";
        demonstrate_smart_pointers();
        std::cout << std::endl;
        
        std::cout << "6. Exception Handling:\n";
        demonstrate_exceptions();
        std::cout << std::endl;
        
        std::cout << "7. Templates (Generic Programming):\n";
        demonstrate_templates();
        std::cout << std::endl;
        
        std::cout << "8. Lambda Functions:\n";
        demonstrate_lambdas();
        std::cout << std::endl;
        
        std::cout << "9. File I/O with Streams:\n";
        demonstrate_file_streams();
        std::cout << std::endl;
        
        // "demonstrate namespace usage"
        StudyGuide::print_message();
        std::cout << "Magic number from namespace: " << StudyGuide::MAGIC_NUMBER << std::endl;
        
    } catch (const std::exception& e) {
        std::cout << "Unexpected exception: " << e.what() << std::endl;
        return 1;
    }
    
    std::cout << "\n=== C++ Study Guide Complete! ===" << std::endl;
    std::cout << "Key advantages over C: OOP, type safety, STL, RAII, exceptions!" << std::endl;
    
    return 0;  // "successful program termination"
}

// ==============================================================================
// C++ vs C COMPARISON SUMMARY
// ==============================================================================

/*
 * KEY DIFFERENCES BETWEEN C++ AND C:
 * 
 * MEMORY MANAGEMENT:
 * C:   malloc/free, manual memory management, prone to leaks
 * C++: Smart pointers, RAII, automatic resource management
 * 
 * STRINGS:
 * C:   char arrays, strcpy, strcat, manual length tracking
 * C++: std::string class, +operator, automatic memory management
 * 
 * ARRAYS:
 * C:   Fixed-size arrays, no bounds checking, pointer arithmetic
 * C++: std::vector, automatic resizing, bounds checking available
 * 
 * ERROR HANDLING:
 * C:   Return codes, checking every function call
 * C++: Exceptions, clean separation of normal and error flow
 * 
 * CODE ORGANIZATION:
 * C:   Functions and structs, global namespace
 * C++: Classes, namespaces, encapsulation, inheritance
 * 
 * TYPE SAFETY:
 * C:   Weak typing, implicit conversions
 * C++: Stronger typing, explicit constructors, const correctness
 * 
 * PROGRAMMING PARADIGMS:
 * C:   Procedural programming only
 * C++: Object-oriented, generic, functional programming support
 * 
 * STANDARD LIBRARY:
 * C:   Basic functions, manual implementation needed
 * C++: Rich STL with containers, algorithms, utilities
 */

/*
 * C++ PROGRAMMER VOCABULARY:
 * 
 * - "Instantiate an object" - Create an instance of a class
 * - "Constructor/Destructor" - Special methods for object lifecycle
 * - "Encapsulation" - Hiding internal details, public interface
 * - "Inheritance" - Creating new classes based on existing ones
 * - "Polymorphism" - Same interface, different implementations
 * - "Virtual function" - Function that can be overridden in derived classes
 * - "Template specialization" - Custom implementation for specific types
 * - "STL container" - Standard library data structures
 * - "Iterator" - Object that points to elements in containers
 * - "Lambda expression" - Anonymous function defined inline
 * - "RAII" - Resource Acquisition Is Initialization
 * - "Exception safety" - Code that handles exceptions properly
 * - "Const correctness" - Proper use of const keyword
 * - "Move semantics" - Efficiently transferring resources
 * - "Smart pointer" - Automatic memory management wrapper
 * - "Namespace pollution" - Too many names in global namespace
 * - "Template metaprogramming" - Code that generates code at compile time
 * - "Standard Template Library" - C++ standard containers and algorithms
 * - "Object lifetime" - When objects are created and destroyed
 * - "Stack unwinding" - Cleaning up when exceptions are thrown
 */
