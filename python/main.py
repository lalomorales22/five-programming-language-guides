#!/usr/bin/env python3
"""
Python Programming Study Guide - Elegant and Readable Code
Author: Student Learning Python Programming
Purpose: Understanding Python's philosophy and how it differs from C/C++

This file demonstrates Python's approach to programming with its emphasis on
readability, simplicity, and the "Pythonic" way of doing things.

Python Philosophy (from 'import this'):
- Beautiful is better than ugly
- Explicit is better than implicit  
- Simple is better than complex
- Readability counts
- There should be one obvious way to do it
"""

import os           # "for operating system interface"
import sys          # "system-specific parameters and functions"
import json         # "JSON encoder and decoder - built into Python!"
import random       # "generate random numbers"
import datetime     # "date and time handling"
from collections import defaultdict, Counter  # "specialized containers"
from typing import List, Dict, Optional       # "type hints for better code documentation"
import math         # "mathematical functions"

# ==============================================================================
# SECTION 1: PYTHON PHILOSOPHY vs C/C++
# ==============================================================================

"""
PYTHON vs C/C++ PARADIGMS:
- Python is MULTI-PARADIGM: procedural, OOP, functional
- INTERPRETED not compiled: "run code directly without compilation step"
- DYNAMIC TYPING: "variables don't need type declarations"
- AUTOMATIC MEMORY MANAGEMENT: "garbage collector handles memory for you"
- "Python prioritizes developer productivity over execution speed"
"""

def show_python_philosophy():
    """Demonstrate core Python concepts that make it different from C/C++"""
    
    # NO TYPE DECLARATIONS NEEDED - "Python figures out types dynamically"
    message = "Hello, Python!"        # string
    number = 42                       # int  
    pi_value = 3.14159               # float
    is_awesome = True                # bool
    my_list = [1, 2, 3, "mixed"]     # list can hold different types!
    
    print("=== Python's Dynamic Nature ===")
    print(f"Message: {message} (type: {type(message).__name__})")
    print(f"Number: {number} (type: {type(number).__name__})")
    print(f"Pi: {pi_value} (type: {type(pi_value).__name__})")
    print(f"Boolean: {is_awesome} (type: {type(is_awesome).__name__})")
    print(f"Mixed list: {my_list} (type: {type(my_list).__name__})")
    
    # DUCK TYPING - "if it walks like a duck and quacks like a duck, it's a duck"
    def make_sound(animal):
        """This function works with any object that has a 'sound' method"""
        return animal.sound()
    
    class Dog:
        def sound(self): return "Woof!"
    
    class Cat:
        def sound(self): return "Meow!"
    
    # "No inheritance needed - just needs a 'sound' method"
    dog = Dog()
    cat = Cat()
    
    print(f"\nDuck typing demo:")
    print(f"Dog says: {make_sound(dog)}")
    print(f"Cat says: {make_sound(cat)}")

# ==============================================================================
# SECTION 2: STRINGS AND TEXT PROCESSING (PYTHON'S SUPERPOWER)
# ==============================================================================

def demonstrate_string_power():
    """Show how Python makes string handling incredibly easy"""
    
    print("=== String Handling in Python ===")
    
    # STRING LITERALS - "multiple ways to define strings"
    single_quote = 'Single quotes work'
    double_quote = "Double quotes too"
    triple_quote = """
    Triple quotes let you write
    multi-line strings easily!
    No need for \\n everywhere.
    """
    
    # F-STRINGS - "formatted string literals, Python 3.6+"
    name = "Alice"
    age = 25
    height = 5.6
    
    # "f-strings are the most Pythonic way to format strings"
    introduction = f"Hi, I'm {name}, {age} years old, and {height} feet tall"
    print(introduction)
    
    # STRING METHODS - "strings have tons of built-in methods"
    sample_text = "  Python Programming is Amazing!  "
    
    print(f"Original: '{sample_text}'")
    print(f"Stripped: '{sample_text.strip()}'")              # remove whitespace
    print(f"Lower: '{sample_text.lower()}'")                 # to lowercase
    print(f"Upper: '{sample_text.upper()}'")                 # to uppercase
    print(f"Title: '{sample_text.title()}'")                 # title case
    print(f"Replaced: '{sample_text.replace('Amazing', 'Awesome')}'")
    
    # STRING SLICING - "extract parts of strings easily"
    text = "Python Programming"
    print(f"\nString slicing examples:")
    print(f"Full string: '{text}'")
    print(f"First 6 chars: '{text[:6]}'")          # from start to index 6
    print(f"Last 11 chars: '{text[-11:]}'")        # last 11 characters
    print(f"Every 2nd char: '{text[::2]}'")        # every second character
    print(f"Reversed: '{text[::-1]}'")             # reverse the string
    
    # STRING OPERATIONS vs C
    words = ["Python", "is", "much", "easier", "than", "C"]
    sentence = " ".join(words)                      # join list into string
    word_list = sentence.split()                    # split string into list
    
    print(f"\nJoined words: '{sentence}'")
    print(f"Split back: {word_list}")

# ==============================================================================
# SECTION 3: LISTS AND DATA STRUCTURES (DYNAMIC AND POWERFUL)
# ==============================================================================

def demonstrate_collections():
    """Show Python's amazing built-in data structures"""
    
    print("=== Python Collections ===")
    
    # LISTS - "dynamic arrays that can hold anything"
    numbers = [1, 2, 3, 4, 5]
    mixed_list = [1, "hello", 3.14, True, [1, 2, 3]]  # "can mix types!"
    
    print(f"Numbers: {numbers}")
    print(f"Mixed list: {mixed_list}")
    
    # LIST METHODS - "so many useful operations built-in"
    numbers.append(6)                    # add to end
    numbers.insert(0, 0)                 # insert at beginning
    numbers.extend([7, 8, 9])           # add multiple items
    
    print(f"After modifications: {numbers}")
    print(f"Length: {len(numbers)}")
    print(f"Sum: {sum(numbers)}")
    print(f"Max: {max(numbers)}")
    print(f"Min: {min(numbers)}")
    
    # LIST COMPREHENSIONS - "concise way to create lists"
    squares = [x**2 for x in range(10)]                    # squares of 0-9
    even_squares = [x**2 for x in range(10) if x % 2 == 0] # even squares only
    
    print(f"\nSquares: {squares}")
    print(f"Even squares: {even_squares}")
    
    # DICTIONARIES - "key-value pairs, like maps in C++"
    student = {
        "name": "Alice Johnson",
        "age": 20,
        "grades": [85, 92, 78, 90],
        "is_enrolled": True
    }
    
    print(f"\nStudent info: {student}")
    print(f"Name: {student['name']}")
    print(f"Average grade: {sum(student['grades']) / len(student['grades']):.1f}")
    
    # DICTIONARY METHODS
    print(f"Keys: {list(student.keys())}")
    print(f"Values: {list(student.values())}")
    
    # SETS - "unique collections, great for removing duplicates"
    numbers_with_duplicates = [1, 2, 2, 3, 3, 3, 4, 5]
    unique_numbers = set(numbers_with_duplicates)
    
    print(f"\nWith duplicates: {numbers_with_duplicates}")
    print(f"Unique only: {unique_numbers}")
    
    # SET OPERATIONS
    set_a = {1, 2, 3, 4, 5}
    set_b = {4, 5, 6, 7, 8}
    
    print(f"Set A: {set_a}")
    print(f"Set B: {set_b}")
    print(f"Union (A | B): {set_a | set_b}")
    print(f"Intersection (A & B): {set_a & set_b}")
    print(f"Difference (A - B): {set_a - set_b}")

# ==============================================================================
# SECTION 4: FUNCTIONS AND PYTHON'S FLEXIBILITY
# ==============================================================================

def demonstrate_functions():
    """Show Python's flexible function features"""
    
    print("=== Python Functions ===")
    
    # DEFAULT ARGUMENTS - "much cleaner than C++"
    def greet(name, greeting="Hello", punctuation="!"):
        return f"{greeting}, {name}{punctuation}"
    
    print(greet("Alice"))                           # uses defaults
    print(greet("Bob", "Hi"))                      # custom greeting
    print(greet("Charlie", "Hey", "?"))           # all custom
    print(greet("Diana", punctuation="."))        # keyword argument
    
    # VARIABLE ARGUMENTS - "*args and **kwargs"
    def flexible_function(*args, **kwargs):
        """Function that accepts any number of arguments"""
        print(f"Positional args: {args}")
        print(f"Keyword args: {kwargs}")
        
        total = sum(arg for arg in args if isinstance(arg, (int, float)))
        return total
    
    result = flexible_function(1, 2, 3, name="Python", version=3.9)
    print(f"Sum of numbers: {result}")
    
    # LAMBDA FUNCTIONS - "anonymous functions, great for functional programming"
    numbers = [1, 2, 3, 4, 5, 6, 7, 8, 9, 10]
    
    # "filter, map, and reduce are functional programming staples"
    even_numbers = list(filter(lambda x: x % 2 == 0, numbers))
    squared_numbers = list(map(lambda x: x**2, numbers))
    
    print(f"\nOriginal: {numbers}")
    print(f"Even numbers: {even_numbers}")
    print(f"Squared: {squared_numbers}")
    
    # FUNCTION ANNOTATIONS - "type hints for better documentation"
    def calculate_average(grades: List[int]) -> float:
        """Calculate average of grades with type hints"""
        if not grades:
            return 0.0
        return sum(grades) / len(grades)
    
    test_grades = [85, 92, 78, 90, 88]
    avg = calculate_average(test_grades)
    print(f"Average grade: {avg:.1f}")

# ==============================================================================
# SECTION 5: CLASSES AND OOP (PYTHONIC STYLE)
# ==============================================================================

class Student:
    """A Pythonic class demonstrating OOP concepts"""
    
    # CLASS VARIABLE - "shared by all instances"
    school_name = "Python University"
    student_count = 0
    
    def __init__(self, name: str, age: int, major: str = "Undeclared"):
        """Constructor - called when creating new student"""
        self.name = name                    # instance variable
        self.age = age
        self.major = major
        self.grades = []
        self._gpa = 0.0                    # "private" variable (convention)
        Student.student_count += 1          # increment class variable
        
        print(f"Student {self.name} enrolled!")
    
    def add_grade(self, grade: int) -> None:
        """Add a grade and recalculate GPA"""
        if 0 <= grade <= 100:
            self.grades.append(grade)
            self._calculate_gpa()
        else:
            print(f"Invalid grade: {grade}")
    
    def _calculate_gpa(self) -> None:
        """Private method to calculate GPA"""
        if self.grades:
            # "convert percentage to 4.0 scale"
            self._gpa = sum(self.grades) / len(self.grades) / 25
    
    @property
    def gpa(self) -> float:
        """Property decorator - access like attribute but calculated"""
        return round(self._gpa, 2)
    
    @classmethod
    def get_student_count(cls) -> int:
        """Class method - operates on the class itself"""
        return cls.student_count
    
    @staticmethod
    def is_passing_grade(grade: int) -> bool:
        """Static method - utility function related to class"""
        return grade >= 60
    
    def __str__(self) -> str:
        """String representation of the object"""
        return f"Student({self.name}, {self.age}, {self.major})"
    
    def __repr__(self) -> str:
        """Developer representation of the object"""
        return f"Student(name='{self.name}', age={self.age}, major='{self.major}')"
    
    def __len__(self) -> int:
        """Make len() work on our object"""
        return len(self.grades)

# INHERITANCE - "Pythonic inheritance"
class GraduateStudent(Student):
    """Graduate student inherits from Student"""
    
    def __init__(self, name: str, age: int, major: str, thesis_topic: str):
        super().__init__(name, age, major)  # call parent constructor
        self.thesis_topic = thesis_topic
        self.advisor = None
    
    def assign_advisor(self, advisor_name: str) -> None:
        """Method specific to graduate students"""
        self.advisor = advisor_name
        print(f"{self.name} assigned to advisor {advisor_name}")
    
    def __str__(self) -> str:
        """Override parent's string representation"""
        return f"GradStudent({self.name}, {self.thesis_topic})"

def demonstrate_classes():
    """Show Python's OOP capabilities"""
    
    print("=== Object-Oriented Programming in Python ===")
    
    # "create student objects"
    alice = Student("Alice Johnson", 20, "Computer Science")
    bob = Student("Bob Smith", 22, "Mathematics") 
    charlie = GraduateStudent("Charlie Brown", 24, "Physics", "Quantum Computing")
    
    # "add grades"
    alice.add_grade(85)
    alice.add_grade(92)
    alice.add_grade(78)
    
    bob.add_grade(88)
    bob.add_grade(95)
    
    charlie.add_grade(96)
    charlie.add_grade(89)
    charlie.assign_advisor("Dr. Einstein")
    
    print(f"\nStudent info:")
    print(f"{alice} - GPA: {alice.gpa}")
    print(f"{bob} - GPA: {bob.gpa}")
    print(f"{charlie} - GPA: {charlie.gpa}")
    
    print(f"\nTotal students: {Student.get_student_count()}")
    print(f"Alice has {len(alice)} grades")
    print(f"Is 75 passing? {Student.is_passing_grade(75)}")

# ==============================================================================
# SECTION 6: FILE I/O AND CONTEXT MANAGERS
# ==============================================================================

def demonstrate_file_handling():
    """Show Python's elegant file handling"""
    
    print("=== File I/O in Python ===")
    
    # CONTEXT MANAGERS - "with statement ensures files are properly closed"
    data_to_write = {
        "students": [
            {"name": "Alice", "age": 20, "grades": [85, 92, 78]},
            {"name": "Bob", "age": 22, "grades": [88, 95]},
            {"name": "Charlie", "age": 24, "grades": [96, 89]}
        ],
        "school": "Python University",
        "year": 2025
    }
    
    # WRITE JSON DATA - "Python makes JSON handling trivial"
    with open("student_data.json", "w") as file:
        json.dump(data_to_write, file, indent=2)  # "pretty printing with indent"
    
    print("JSON data written to file!")
    
    # READ JSON DATA
    with open("student_data.json", "r") as file:
        loaded_data = json.load(file)
    
    print("Loaded data from JSON:")
    for student in loaded_data["students"]:
        avg_grade = sum(student["grades"]) / len(student["grades"])
        print(f"{student['name']}: {avg_grade:.1f} average")
    
    # TEXT FILE HANDLING
    with open("sample.txt", "w") as file:
        file.write("Python makes file I/O easy!\n")
        file.write("No need to worry about closing files.\n")
        file.write("Context managers handle it automatically!\n")
    
    # READ TEXT FILE - "multiple ways to read"
    print("\nReading text file:")
    with open("sample.txt", "r") as file:
        content = file.read()           # read entire file
        print(content)
    
    # READ LINE BY LINE
    print("Reading line by line:")
    with open("sample.txt", "r") as file:
        for line_num, line in enumerate(file, 1):  # "enumerate adds line numbers"
            print(f"Line {line_num}: {line.strip()}")

# ==============================================================================
# SECTION 7: ERROR HANDLING (PYTHON EXCEPTIONS)
# ==============================================================================

def demonstrate_exception_handling():
    """Show Python's exception handling"""
    
    print("=== Exception Handling in Python ===")
    
    def safe_divide(a: float, b: float) -> float:
        """Division with proper error handling"""
        if b == 0:
            raise ValueError("Cannot divide by zero!")
        return a / b
    
    def safe_list_access(my_list: list, index: int):
        """List access with error handling"""
        if index >= len(my_list):
            raise IndexError(f"Index {index} out of range for list of length {len(my_list)}")
        return my_list[index]
    
    # TRY/EXCEPT BLOCKS
    test_cases = [
        (10, 2),    # normal case
        (10, 0),    # division by zero
        (5, 3)      # normal case
    ]
    
    for a, b in test_cases:
        try:
            result = safe_divide(a, b)
            print(f"{a} / {b} = {result}")
        except ValueError as e:
            print(f"Math error: {e}")
        except Exception as e:
            print(f"Unexpected error: {e}")
    
    # MULTIPLE EXCEPTION TYPES
    my_list = [1, 2, 3, 4, 5]
    test_indices = [0, 2, 10, -1]
    
    for index in test_indices:
        try:
            value = safe_list_access(my_list, index)
            print(f"List[{index}] = {value}")
        except IndexError as e:
            print(f"Index error: {e}")
        except Exception as e:
            print(f"Other error: {e}")
    
    # FINALLY BLOCK - "always executes"
    try:
        print("Trying something risky...")
        risky_operation = 1 / 1  # this works
        print("Success!")
    except Exception as e:
        print(f"Error occurred: {e}")
    finally:
        print("This always runs - great for cleanup!")

# ==============================================================================
# SECTION 8: FUNCTIONAL PROGRAMMING FEATURES
# ==============================================================================

def demonstrate_functional_programming():
    """Show Python's functional programming capabilities"""
    
    print("=== Functional Programming in Python ===")
    
    # HIGHER-ORDER FUNCTIONS
    numbers = list(range(1, 11))  # [1, 2, 3, ..., 10]
    
    print(f"Original numbers: {numbers}")
    
    # MAP - "apply function to each element"
    squared = list(map(lambda x: x**2, numbers))
    print(f"Squared: {squared}")
    
    # FILTER - "keep elements that match condition"
    even_numbers = list(filter(lambda x: x % 2 == 0, numbers))
    print(f"Even numbers: {even_numbers}")
    
    # LIST COMPREHENSIONS - "Pythonic way to do map/filter"
    cubed = [x**3 for x in numbers]                    # map equivalent
    odd_squares = [x**2 for x in numbers if x % 2 == 1]  # filter + map
    
    print(f"Cubed: {cubed}")
    print(f"Odd squares: {odd_squares}")
    
    # GENERATOR EXPRESSIONS - "memory efficient for large data"
    large_squares = (x**2 for x in range(1000000))  # doesn't create full list
    first_10_squares = [next(large_squares) for _ in range(10)]
    print(f"First 10 large squares: {first_10_squares}")
    
    # ZIP - "combine multiple iterables"
    names = ["Alice", "Bob", "Charlie", "Diana"]
    ages = [20, 22, 24, 21]
    majors = ["CS", "Math", "Physics", "Biology"]
    
    students = list(zip(names, ages, majors))
    print(f"\nStudent data:")
    for name, age, major in students:
        print(f"{name}, {age}, {major}")
    
    # ENUMERATE - "add indices to any iterable"
    print(f"\nEnumerated list:")
    for index, name in enumerate(names):
        print(f"Student {index + 1}: {name}")

# ==============================================================================
# SECTION 9: MODERN PYTHON FEATURES
# ==============================================================================

def demonstrate_modern_features():
    """Show Python 3.6+ features and best practices"""
    
    print("=== Modern Python Features ===")
    
    # F-STRINGS with expressions
    import math
    radius = 5
    area = f"Circle area: {math.pi * radius**2:.2f}"
    print(area)
    
    # DATACLASSES - "easy way to create classes for data"
    from dataclasses import dataclass, field
    from typing import List
    
    @dataclass
    class Course:
        name: str
        credits: int
        students: List[str] = field(default_factory=list)
        
        def add_student(self, student_name: str):
            self.students.append(student_name)
        
        def __str__(self):
            return f"{self.name} ({self.credits} credits) - {len(self.students)} students"
    
    # "dataclass automatically creates __init__, __repr__, etc."
    cs101 = Course("Intro to Programming", 3)
    cs101.add_student("Alice")
    cs101.add_student("Bob")
    
    print(f"Course: {cs101}")
    
    # PATHLIB - "modern path handling"
    from pathlib import Path
    
    current_dir = Path(".")
    python_files = list(current_dir.glob("*.py"))
    print(f"Python files in current directory: {len(python_files)}")
    
    # COLLECTIONS MODULE - "specialized containers"
    from collections import Counter, defaultdict
    
    # Counter - "count occurrences automatically"
    text = "python programming is awesome and python is easy"
    word_count = Counter(text.split())
    print(f"\nWord frequencies: {word_count}")
    print(f"Most common: {word_count.most_common(3)}")
    
    # defaultdict - "dictionary with default values"
    grades_by_student = defaultdict(list)
    
    # "no need to check if key exists"
    grades_by_student["Alice"].append(85)
    grades_by_student["Alice"].append(92)
    grades_by_student["Bob"].append(78)
    
    print(f"Grades: {dict(grades_by_student)}")

# ==============================================================================
# SECTION 10: PYTHON'S STANDARD LIBRARY POWER
# ==============================================================================

def demonstrate_standard_library():
    """Show Python's incredible standard library"""
    
    print("=== Python's Rich Standard Library ===")
    
    # DATETIME - "comprehensive date/time handling"
    now = datetime.datetime.now()
    future_date = now + datetime.timedelta(days=30)
    
    print(f"Current time: {now.strftime('%Y-%m-%d %H:%M:%S')}")
    print(f"30 days later: {future_date.strftime('%Y-%m-%d')}")
    
    # RANDOM - "random number generation"
    print(f"\nRandom examples:")
    print(f"Random integer 1-10: {random.randint(1, 10)}")
    print(f"Random float 0-1: {random.random():.3f}")
    
    choices = ["apple", "banana", "cherry", "date"]
    print(f"Random choice: {random.choice(choices)}")
    
    # Shuffle a list
    deck = list(range(1, 53))  # deck of cards
    random.shuffle(deck)
    print(f"Shuffled deck (first 5): {deck[:5]}")
    
    # OS MODULE - "operating system interface"
    print(f"\nSystem information:")
    print(f"Current directory: {os.getcwd()}")
    print(f"Python version: {sys.version.split()[0]}")
    print(f"Platform: {sys.platform}")
    
    # MATH MODULE - "mathematical functions"
    print(f"\nMath functions:")
    print(f"sqrt(16) = {math.sqrt(16)}")
    print(f"factorial(5) = {math.factorial(5)}")
    print(f"sin(π/2) = {math.sin(math.pi/2):.3f}")

# ==============================================================================
# MAIN FUNCTION - BRINGING IT ALL TOGETHER
# ==============================================================================

def main():
    """Main function demonstrating all Python concepts"""
    
    print("🐍 === PYTHON PROGRAMMING STUDY GUIDE === 🐍")
    print("Comparing Python's elegance to C/C++\n")
    
    try:
        # "demonstrate each Python concept"
        show_python_philosophy()
        print("\n" + "="*50 + "\n")
        
        demonstrate_string_power()
        print("\n" + "="*50 + "\n")
        
        demonstrate_collections()
        print("\n" + "="*50 + "\n")
        
        demonstrate_functions()
        print("\n" + "="*50 + "\n")
        
        demonstrate_classes()
        print("\n" + "="*50 + "\n")
        
        demonstrate_file_handling()
        print("\n" + "="*50 + "\n")
        
        demonstrate_exception_handling()
        print("\n" + "="*50 + "\n")
        
        demonstrate_functional_programming()
        print("\n" + "="*50 + "\n")
        
        demonstrate_modern_features()
        print("\n" + "="*50 + "\n")
        
        demonstrate_standard_library()
        
    except Exception as e:
        print(f"An error occurred: {e}")
        import traceback
        traceback.print_exc()
    
    print("\n🎉 === PYTHON STUDY GUIDE COMPLETE! === 🎉")
    print("Python advantages: Readable, concise, batteries included!")
    print("Perfect for rapid development and prototyping!")

# ==============================================================================
# PYTHON vs C/C++ COMPARISON
# ==============================================================================

"""
KEY DIFFERENCES PYTHON vs C/C++:

MEMORY MANAGEMENT:
C:     malloc/free, manual management, memory leaks possible
C++:   RAII, smart pointers, deterministic destruction  
Python: Garbage collection, automatic cleanup, no manual memory management

TYPING SYSTEM:
C:     Static typing, compile-time type checking
C++:   Static typing with some type inference (auto)
Python: Dynamic typing, runtime type checking, duck typing

CODE LENGTH:
C:     Verbose, lots of boilerplate, manual error checking
C++:   Less verbose than C, but still explicit
Python: Very concise, "executable pseudocode"

DEVELOPMENT SPEED:
C:     Slow development, fast execution
C++:   Medium development speed, fast execution
Python: Very fast development, slower execution

ERROR HANDLING:
C:     Return codes, manual checking required
C++:   Exceptions with RAII for cleanup
Python: Exceptions with automatic resource management

STANDARD LIBRARY:
C:     Minimal standard library
C++:   Good standard library (STL)
Python: Massive "batteries included" standard library

LEARNING CURVE:
C:     Steep learning curve, low-level concepts
C++:   Very steep, multiple paradigms, complex
Python: Gentle learning curve, beginner-friendly

DEPLOYMENT:
C:     Compile to native executable
C++:   Compile to native executable
Python: Interpreted, requires Python runtime
"""

"""
PYTHON PROGRAMMER VOCABULARY:

- "Pythonic" - Code that follows Python's idioms and style
- "Duck typing" - If it behaves like a type, treat it as that type
- "List comprehension" - Concise way to create lists with filtering/mapping
- "Generator" - Iterator that yields values lazily to save memory
- "Decorator" - Function that wraps another function to extend behavior
- "Context manager" - Object that defines runtime context for executing code
- "Magic methods" - Special methods like __init__, __str__ that define behavior
- "EAFP" - Easier to Ask for Forgiveness than Permission (try/except style)
- "LBYL" - Look Before You Leap (check conditions first)
- "PEP 8" - Python's style guide for writing clean code
- "Zen of Python" - Python's philosophy (import this)
- "REPL" - Read-Eval-Print Loop for interactive Python
- "Virtual environment" - Isolated Python environment for projects
- "pip" - Python package installer
- "PyPI" - Python Package Index, repository of Python packages
- "Iterable" - Object that can be looped over
- "Mutable" - Object that can be changed after creation
- "Immutable" - Object that cannot be changed after creation
- "Slice" - Extract portions of sequences using [start:end:step]
- "Unpacking" - Extract values from sequences into variables
- "f-string" - Formatted string literals for string interpolation
"""

if __name__ == "__main__":
    # "this only runs when script is executed directly, not imported"
    main()
