/*
 * Rust Programming Study Guide - Memory Safety Without Garbage Collection
 * Author: Student Learning Rust Programming
 * Purpose: Understanding Rust's approach to systems programming with safety
 * 
 * This file demonstrates Rust's revolutionary approach to memory management,
 * zero-cost abstractions, and "fearless concurrency" that makes it perfect
 * for systems programming without the pitfalls of C/C++.
 * 
 * Rust's Core Principles:
 * - Memory safety without garbage collection
 * - Zero-cost abstractions
 * - Fearless concurrency
 * - "If it compiles, it probably works correctly"
 */

use std::collections::HashMap;           // "hash map for key-value storage"
use std::fs;                            // "file system operations"
use std::thread;                        // "threading for concurrent programming"
use std::time::Duration;                // "time duration for thread operations"
use std::sync::{Arc, Mutex};           // "atomic reference counting and mutex"
use std::fmt;                           // "formatting traits for custom display"

// ==============================================================================
// SECTION 1: RUST'S REVOLUTIONARY MEMORY MANAGEMENT
// ==============================================================================

/*
 * RUST'S OWNERSHIP SYSTEM:
 * - Every value has exactly ONE owner
 * - When the owner goes out of scope, the value is automatically dropped
 * - Values can be moved (ownership transfer) or borrowed (temporary access)
 * - "The borrow checker ensures memory safety at compile time"
 */

fn demonstrate_ownership() {
    println!("=== Rust's Ownership System ===");
    
    // OWNERSHIP - "each value has exactly one owner"
    let message = String::from("Hello, Rust!");  // message owns the String
    println!("Original message: {}", message);
    
    // MOVING OWNERSHIP - "ownership is transferred"
    let moved_message = message;  // ownership moved to moved_message
    println!("Moved message: {}", moved_message);
    // println!("Original: {}", message); // This would cause compile error!
    
    // BORROWING - "temporary access without taking ownership"
    let another_message = String::from("Borrowing demo");
    print_message(&another_message);  // borrow with &
    println!("Still own it: {}", another_message);  // still valid!
    
    // MUTABLE BORROWING - "exclusive mutable access"
    let mut mutable_string = String::from("Change me");
    println!("Before: {}", mutable_string);
    
    modify_string(&mut mutable_string);  // mutable borrow
    println!("After: {}", mutable_string);
    
    demonstrate_scope_and_drop();
}

fn print_message(msg: &String) {  // "function borrows the String"
    println!("Borrowed message: {}", msg);
}

fn modify_string(msg: &mut String) {  // "mutable borrow allows modification"
    msg.push_str(" - Modified!");
}

fn demonstrate_scope_and_drop() {
    println!("\n--- Automatic Memory Management ---");
    
    {  // "new scope block"
        let temp_data = String::from("Temporary data");
        println!("Inside scope: {}", temp_data);
    }  // "temp_data is automatically dropped here - no memory leaks!"
    
    println!("Outside scope - temp_data was automatically cleaned up!");
}

// ==============================================================================
// SECTION 2: RUST'S TYPE SYSTEM AND SAFETY
// ==============================================================================

// ENUMS - "more powerful than C enums, similar to algebraic data types"
#[derive(Debug, Clone)]  // "automatically implement Debug and Clone traits"
enum Grade {
    Letter(char),           // "variant with associated data"
    Percentage(u8),         // "another variant with different data"
    PassFail(bool),         // "yet another variant"
}

// STRUCTS - "similar to C++ classes but with Rust's ownership rules"
#[derive(Debug, Clone)]
struct Student {
    name: String,           // "owned String data"
    age: u8,               // "unsigned 8-bit integer"
    grades: Vec<Grade>,    // "vector of grades - dynamic array"
    is_enrolled: bool,
}

impl Student {  // "implementation block - like methods in C++"
    // ASSOCIATED FUNCTION - "like static methods in C++"
    fn new(name: String, age: u8) -> Student {
        Student {
            name,           // "shorthand field initialization"
            age,
            grades: Vec::new(),  // "empty vector"
            is_enrolled: true,
        }
    }
    
    // METHODS - "functions that take &self, &mut self, or self"
    fn add_grade(&mut self, grade: Grade) {
        self.grades.push(grade);
    }
    
    fn calculate_average(&self) -> f64 {
        if self.grades.is_empty() {
            return 0.0;
        }
        
        let mut total = 0.0;
        let mut count = 0;
        
        for grade in &self.grades {  // "iterate over borrowed grades"
            match grade {  // "pattern matching - Rust's superpower!"
                Grade::Letter(letter) => {
                    total += match letter {
                        'A' => 90.0,
                        'B' => 80.0,
                        'C' => 70.0,
                        'D' => 60.0,
                        'F' => 0.0,
                        _ => 75.0,  // "default case"
                    };
                    count += 1;
                }
                Grade::Percentage(percent) => {
                    total += *percent as f64;  // "dereference and cast"
                    count += 1;
                }
                Grade::PassFail(passed) => {
                    total += if *passed { 85.0 } else { 0.0 };
                    count += 1;
                }
            }
        }
        
        total / count as f64
    }
    
    fn is_honor_roll(&self) -> bool {
        self.calculate_average() >= 85.0
    }
}

// DISPLAY TRAIT IMPLEMENTATION - "custom string representation"
impl fmt::Display for Student {
    fn fmt(&self, f: &mut fmt::Formatter) -> fmt::Result {
        write!(f, "{} (age {}, {} grades)", self.name, self.age, self.grades.len())
    }
}

fn demonstrate_structs_and_enums() {
    println!("\n=== Structs and Enums ===");
    
    // "create students using associated function"
    let mut alice = Student::new(String::from("Alice Johnson"), 20);
    let mut bob = Student::new(String::from("Bob Smith"), 22);
    
    // "add different types of grades"
    alice.add_grade(Grade::Letter('A'));
    alice.add_grade(Grade::Percentage(92));
    alice.add_grade(Grade::PassFail(true));
    
    bob.add_grade(Grade::Letter('B'));
    bob.add_grade(Grade::Percentage(78));
    
    println!("Alice: {}", alice);
    println!("Alice's average: {:.1}", alice.calculate_average());
    println!("Alice honor roll: {}", alice.is_honor_roll());
    
    println!("Bob: {}", bob);
    println!("Bob's average: {:.1}", bob.calculate_average());
    println!("Bob honor roll: {}", bob.is_honor_roll());
    
    // PATTERN MATCHING - "Rust's most powerful feature"
    for (i, grade) in alice.grades.iter().enumerate() {
        match grade {
            Grade::Letter(letter) => println!("Grade {}: Letter {}", i + 1, letter),
            Grade::Percentage(percent) => println!("Grade {}: {}%", i + 1, percent),
            Grade::PassFail(passed) => println!("Grade {}: {}", i + 1, 
                if *passed { "Pass" } else { "Fail" }),
        }
    }
}

// ==============================================================================
// SECTION 3: ERROR HANDLING - NO EXCEPTIONS, JUST RESULTS
// ==============================================================================

/*
 * RUST'S ERROR HANDLING:
 * - No exceptions! Uses Result<T, E> and Option<T> types
 * - Errors are values that must be handled explicitly
 * - "If it compiles, you've handled all possible errors"
 */

#[derive(Debug)]
enum MathError {
    DivisionByZero,
    InvalidInput,
}

fn safe_divide(a: f64, b: f64) -> Result<f64, MathError> {
    if b == 0.0 {
        Err(MathError::DivisionByZero)  // "return error variant"
    } else if a.is_nan() || b.is_nan() {
        Err(MathError::InvalidInput)
    } else {
        Ok(a / b)  // "return success variant"
    }
}

fn find_student_by_name<'a>(students: &'a [Student], name: &str) -> Option<&'a Student> {
    // "Option<T> for values that might not exist"
    // "lifetime 'a ensures returned reference lives as long as students slice"
    students.iter().find(|student| student.name == name)
}

fn demonstrate_error_handling() {
    println!("\n=== Error Handling with Result and Option ===");
    
    // RESULT TYPE HANDLING
    let test_cases = vec![(10.0, 2.0), (10.0, 0.0), (5.0, 3.0)];
    
    for (a, b) in test_cases {
        match safe_divide(a, b) {  // "pattern match on Result"
            Ok(result) => println!("{} / {} = {:.2}", a, b, result),
            Err(MathError::DivisionByZero) => println!("Error: Cannot divide {} by zero!", a),
            Err(MathError::InvalidInput) => println!("Error: Invalid input values"),
        }
    }
    
    // OPTION TYPE HANDLING
    let students = vec![
        Student::new(String::from("Alice"), 20),
        Student::new(String::from("Bob"), 22),
        Student::new(String::from("Charlie"), 19),
    ];
    
    let search_names = vec!["Alice", "David", "Charlie"];
    
    for name in search_names {
        match find_student_by_name(&students, name) {
            Some(student) => println!("Found student: {}", student),
            None => println!("Student '{}' not found", name),
        }
    }
    
    // THE ? OPERATOR - "syntactic sugar for error propagation"
    fn calculate_and_display(a: f64, b: f64) -> Result<(), MathError> {
        let result = safe_divide(a, b)?;  // "? automatically returns Err if present"
        println!("Calculation result: {:.2}", result);
        Ok(())
    }
    
    println!("\nUsing ? operator:");
    let _ = calculate_and_display(15.0, 3.0);  // "success case"
    let _ = calculate_and_display(10.0, 0.0);  // "error case"
}

// ==============================================================================
// SECTION 4: COLLECTIONS AND ITERATORS
// ==============================================================================

fn demonstrate_collections() {
    println!("\n=== Collections and Iterators ===");
    
    // VECTORS - "dynamic arrays, similar to C++ vector"
    let mut numbers: Vec<i32> = vec![1, 2, 3, 4, 5];
    numbers.push(6);
    numbers.extend(vec![7, 8, 9]);
    
    println!("Numbers: {:?}", numbers);
    println!("Length: {}", numbers.len());
    
    // HASH MAPS - "key-value storage"
    let mut student_ages: HashMap<String, u8> = HashMap::new();
    student_ages.insert(String::from("Alice"), 20);
    student_ages.insert(String::from("Bob"), 22);
    student_ages.insert(String::from("Charlie"), 19);
    
    // "accessing HashMap values returns Option<&V>"
    match student_ages.get("Alice") {
        Some(age) => println!("Alice is {} years old", age),
        None => println!("Alice not found"),
    }
    
    // ITERATORS - "functional programming style, zero-cost abstractions"
    println!("\n--- Iterator Magic ---");
    
    let original = vec![1, 2, 3, 4, 5, 6, 7, 8, 9, 10];
    
    // "chaining iterator operations - lazy evaluation until collect()"
    let even_squares: Vec<i32> = original
        .iter()                           // "create iterator"
        .filter(|&&x| x % 2 == 0)        // "keep only even numbers"
        .map(|&x| x * x)                 // "square each number"
        .collect();                      // "consume iterator into collection"
    
    println!("Original: {:?}", original);
    println!("Even squares: {:?}", even_squares);
    
    // MORE ITERATOR OPERATIONS
    let sum: i32 = original.iter().sum();
    let max = original.iter().max().unwrap();  // "unwrap the Option"
    let min = original.iter().min().unwrap();
    
    println!("Sum: {}, Max: {}, Min: {}", sum, max, min);
    
    // FOR LOOPS WITH RANGES
    println!("\nRange iterations:");
    for i in 0..5 {  // "exclusive range"
        print!("{} ", i);
    }
    println!();
    
    for i in 0..=5 {  // "inclusive range"
        print!("{} ", i);
    }
    println!();
}

// ==============================================================================
// SECTION 5: OWNERSHIP PATTERNS AND SMART POINTERS
// ==============================================================================

use std::rc::Rc;  // "reference counted smart pointer"

fn demonstrate_smart_pointers() {
    println!("\n=== Smart Pointers and Memory Management ===");
    
    // BOX - "heap allocation with single ownership"
    let boxed_number = Box::new(42);
    println!("Boxed number: {}", boxed_number);
    
    // RC - "reference counted for multiple ownership"
    let shared_data = Rc::new(String::from("Shared string"));
    let _reference1 = Rc::clone(&shared_data);  // "increment reference count"
    let _reference2 = Rc::clone(&shared_data);
    
    println!("Shared data: {}", shared_data);
    println!("Reference count: {}", Rc::strong_count(&shared_data));
    
    // DEMONSTRATE AUTOMATIC CLEANUP
    {
        let _local_ref = Rc::clone(&shared_data);
        println!("Inside scope, ref count: {}", Rc::strong_count(&shared_data));
    }  // "_local_ref dropped here"
    
    println!("Outside scope, ref count: {}", Rc::strong_count(&shared_data));
    
    // VECTOR OF DIFFERENT TYPES USING TRAIT OBJECTS
    trait Describable {
        fn describe(&self) -> String;
    }
    
    impl Describable for Student {
        fn describe(&self) -> String {
            format!("Student: {}", self.name)
        }
    }
    
    #[derive(Debug)]
    struct Course {
        name: String,
        credits: u8,
    }
    
    impl Describable for Course {
        fn describe(&self) -> String {
            format!("Course: {} ({} credits)", self.name, self.credits)
        }
    }
    
    // "trait objects allow different types in same collection"
    let items: Vec<Box<dyn Describable>> = vec![
        Box::new(Student::new(String::from("Alice"), 20)),
        Box::new(Course { name: String::from("Rust Programming"), credits: 3 }),
    ];
    
    println!("\nDescribable items:");
    for item in &items {
        println!("  {}", item.describe());
    }
}

// ==============================================================================
// SECTION 6: CONCURRENCY - FEARLESS PARALLELISM
// ==============================================================================

fn demonstrate_concurrency() {
    println!("\n=== Fearless Concurrency ===");
    
    // BASIC THREADING
    println!("Starting threads...");
    
    let handles: Vec<_> = (0..3)
        .map(|i| {
            thread::spawn(move || {  // "move closure takes ownership"
                println!("Thread {} starting work", i);
                thread::sleep(Duration::from_millis(100 * (i + 1) as u64));
                println!("Thread {} finished work", i);
                i * 2  // "return value"
            })
        })
        .collect();
    
    // "wait for all threads to complete and collect results"
    for (i, handle) in handles.into_iter().enumerate() {
        match handle.join() {
            Ok(result) => println!("Thread {} returned: {}", i, result),
            Err(_) => println!("Thread {} panicked", i),
        }
    }
    
    // SHARED STATE WITH MUTEX AND ARC
    println!("\n--- Shared State Between Threads ---");
    
    let counter = Arc::new(Mutex::new(0));  // "atomic reference to mutex-protected data"
    let mut thread_handles = vec![];
    
    for i in 0..3 {
        let counter_clone = Arc::clone(&counter);  // "clone the Arc, not the data"
        
        let handle = thread::spawn(move || {
            for j in 0..3 {
                let mut num = counter_clone.lock().unwrap();  // "acquire lock"
                *num += 1;
                println!("Thread {} increment {}: counter = {}", i, j + 1, *num);
                // "lock automatically released when 'num' goes out of scope"
                thread::sleep(Duration::from_millis(50));
            }
        });
        
        thread_handles.push(handle);
    }
    
    // "wait for all threads"
    for handle in thread_handles {
        handle.join().unwrap();
    }
    
    println!("Final counter value: {}", *counter.lock().unwrap());
}

// ==============================================================================
// SECTION 7: FILE I/O AND ERROR PROPAGATION
// ==============================================================================

fn demonstrate_file_operations() -> Result<(), Box<dyn std::error::Error>> {
    println!("\n=== File Operations with Error Handling ===");
    
    // WRITE TO FILE
    let student_data = vec![
        Student::new(String::from("Alice Johnson"), 20),
        Student::new(String::from("Bob Smith"), 22),
        Student::new(String::from("Charlie Brown"), 19),
    ];
    
    let mut file_content = String::new();
    for student in &student_data {
        file_content.push_str(&format!("{}\n", student));
    }
    
    fs::write("students.txt", file_content)?;  // "? propagates errors"
    println!("Student data written to students.txt");
    
    // READ FROM FILE
    let content = fs::read_to_string("students.txt")?;
    println!("File contents:");
    println!("{}", content);
    
    // READ LINES
    let lines: Vec<&str> = content.lines().collect();
    println!("Number of lines: {}", lines.len());
    
    Ok(())  // "return success"
}

// ==============================================================================
// SECTION 8: GENERICS AND TRAITS
// ==============================================================================

// GENERIC STRUCT - "works with any type T"
#[derive(Debug)]
struct Container<T> {
    items: Vec<T>,
}

impl<T> Container<T> {
    fn new() -> Self {
        Container {
            items: Vec::new(),
        }
    }
    
    fn add(&mut self, item: T) {
        self.items.push(item);
    }
    
    fn len(&self) -> usize {
        self.items.len()
    }
}

// GENERIC IMPLEMENTATION WITH TRAIT BOUNDS
impl<T: fmt::Display> Container<T> {
    fn display_all(&self) {
        for (i, item) in self.items.iter().enumerate() {
            println!("  Item {}: {}", i + 1, item);
        }
    }
}

// TRAIT DEFINITION - "like interfaces in other languages"
trait Summarizable {
    fn summarize(&self) -> String;
    
    // "default implementation"
    fn summary_with_prefix(&self) -> String {
        format!("Summary: {}", self.summarize())
    }
}

impl Summarizable for Student {
    fn summarize(&self) -> String {
        format!("{} is {} years old with {} grades", 
                self.name, self.age, self.grades.len())
    }
}

fn demonstrate_generics_and_traits() {
    println!("\n=== Generics and Traits ===");
    
    // GENERIC CONTAINERS
    let mut int_container = Container::new();
    int_container.add(10);
    int_container.add(20);
    int_container.add(30);
    
    let mut string_container = Container::new();
    string_container.add(String::from("Hello"));
    string_container.add(String::from("Rust"));
    string_container.add(String::from("World"));
    
    println!("Integer container ({} items):", int_container.len());
    int_container.display_all();
    
    println!("String container ({} items):", string_container.len());
    string_container.display_all();
    
    // TRAIT USAGE
    let alice = Student::new(String::from("Alice"), 20);
    println!("\nTrait methods:");
    println!("{}", alice.summarize());
    println!("{}", alice.summary_with_prefix());
}

// ==============================================================================
// SECTION 9: MACROS - CODE GENERATION
// ==============================================================================

// SIMPLE MACRO - "generates code at compile time"
macro_rules! say_hello {
    () => {
        println!("Hello from a macro!");
    };
    ($name:expr) => {
        println!("Hello, {}!", $name);
    };
}

// MORE COMPLEX MACRO - "create a HashMap with initial values"
macro_rules! hashmap {
    ($( $key:expr => $val:expr ),*) => {
        {
            let mut map = HashMap::new();
            $( map.insert($key, $val); )*
            map
        }
    };
}

fn demonstrate_macros() {
    println!("\n=== Macros - Compile-Time Code Generation ===");
    
    // USE SIMPLE MACRO
    say_hello!();
    say_hello!("Rust");
    
    // USE COMPLEX MACRO
    let ages = hashmap![
        "Alice".to_string() => 20,
        "Bob".to_string() => 22,
        "Charlie".to_string() => 19
    ];
    
    println!("Ages HashMap: {:?}", ages);
    
    // BUILT-IN MACROS WE'VE BEEN USING
    println!("println! is a macro too!");
    println!("vec! creates vectors: {:?}", vec![1, 2, 3]);
    
    // DEBUG MACRO
    let debug_value = 42;
    dbg!(debug_value);  // "prints variable name and value"
}

// ==============================================================================
// MAIN FUNCTION - BRINGING EVERYTHING TOGETHER
// ==============================================================================

fn main() -> Result<(), Box<dyn std::error::Error>> {
    println!("🦀 === RUST PROGRAMMING STUDY GUIDE === 🦀");
    println!("Memory safety without garbage collection!\n");
    
    // "demonstrate each Rust concept"
    demonstrate_ownership();
    
    demonstrate_structs_and_enums();
    
    demonstrate_error_handling();
    
    demonstrate_collections();
    
    demonstrate_smart_pointers();
    
    demonstrate_concurrency();
    
    demonstrate_file_operations()?;  // "propagate any file errors"
    
    demonstrate_generics_and_traits();
    
    demonstrate_macros();
    
    println!("\n🎉 === RUST STUDY GUIDE COMPLETE! === 🎉");
    println!("🦀 Rust advantages: Memory safety + Performance + Concurrency! 🦀");
    println!("Perfect for systems programming without segfaults!");
    
    Ok(())
}

// ==============================================================================
// RUST vs C/C++/PYTHON COMPARISON
// ==============================================================================

/*
KEY DIFFERENCES RUST vs OTHER LANGUAGES:

MEMORY MANAGEMENT:
C:      Manual malloc/free, memory leaks and segfaults possible
C++:    RAII + smart pointers, still possible to have issues
Python: Garbage collection, automatic but with performance cost
Rust:   Ownership system, compile-time memory safety guarantees

ERROR HANDLING:
C:      Return codes, easy to ignore errors
C++:    Exceptions, can forget to handle or properly clean up
Python: Exceptions with automatic cleanup
Rust:   Result/Option types, impossible to ignore errors

CONCURRENCY:
C:      Manual thread management, data races possible
C++:    Threading with locks, still possible to have race conditions
Python: GIL limits true parallelism, but simpler
Rust:   Ownership prevents data races at compile time

TYPE SAFETY:
C:      Weak typing, easy to make mistakes
C++:    Strong typing, but complex with templates
Python: Dynamic typing, runtime errors possible
Rust:   Strong static typing with excellent inference

PERFORMANCE:
C:      Maximum performance, direct control
C++:    High performance with abstractions
Python: Slower due to interpretation and dynamic features
Rust:   Zero-cost abstractions, C-like performance with safety

LEARNING CURVE:
C:      Moderate, but dangerous pitfalls
C++:    Very steep, many complex features
Python: Gentle, beginner-friendly
Rust:   Steep initially, but prevents many classes of bugs

COMPILATION:
C:      Fast compilation, linker stage
C++:    Slow compilation, complex templates
Python: No compilation, interpreted
Rust:   Moderate compilation time, helpful error messages
*/

/*
RUST PROGRAMMER VOCABULARY:

- "Ownership" - System ensuring memory safety without garbage collection
- "Borrowing" - Temporarily accessing data without taking ownership
- "Lifetimes" - How long references are valid, checked at compile time
- "Borrow checker" - Compiler component that enforces ownership rules
- "Move semantics" - Transferring ownership of data between variables
- "Zero-cost abstractions" - High-level features with no runtime overhead
- "Trait" - Shared behavior between types, like interfaces
- "Pattern matching" - Powerful control flow with destructuring
- "Result type" - Enum for handling operations that might fail
- "Option type" - Enum for values that might not exist
- "Cargo" - Rust's package manager and build system
- "Crate" - Package of Rust code (library or executable)
- "Macro" - Code that writes code at compile time
- "Unsafe" - Escape hatch for low-level operations
- "Fearless concurrency" - Safe parallel programming guaranteed by compiler
- "RAII" - Resource Acquisition Is Initialization
- "Drop trait" - Custom cleanup when values go out of scope
- "Deref coercion" - Automatic dereferencing of smart pointers
- "Interior mutability" - Mutating data through immutable references
- "Send/Sync traits" - Marker traits for thread safety
*/
