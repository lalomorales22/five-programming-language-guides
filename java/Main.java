/*
 * Java Programming Study Guide - "Write Once, Run Anywhere"
 * Author: Student Learning Java Programming
 * Purpose: Understanding Java's approach to platform-independent programming
 * 
 * This file demonstrates Java's core philosophy of object-oriented programming,
 * automatic memory management, and cross-platform compatibility that makes it
 * the backbone of enterprise software development.
 * 
 * Java's Core Principles:
 * - "Write Once, Run Anywhere" - bytecode runs on JVM
 * - Pure object-oriented programming (everything is a class)
 * - Automatic garbage collection
 * - Strong type safety with runtime checks
 * - Rich standard library (Java API)
 */

import java.util.*;
import java.io.*;
import java.nio.file.*;
import java.util.concurrent.*;
import java.util.stream.*;
import java.time.*;
import java.util.function.*;

// ==============================================================================
// SECTION 1: JAVA'S CLASS-BASED OBJECT-ORIENTED PROGRAMMING
// ==============================================================================

/*
 * JAVA'S OOP PRINCIPLES:
 * - Everything is an object (except primitives)
 * - Single inheritance with interfaces for multiple inheritance
 * - Encapsulation through access modifiers
 * - "Java programmers think in terms of classes and objects"
 */

// ABSTRACT CLASS - "defines common behavior, cannot be instantiated"
abstract class Person {
    protected String name;           // "protected allows subclass access"
    protected int age;
    
    public Person(String name, int age) {
        this.name = name;            // "this keyword refers to current instance"
        this.age = age;
    }
    
    // ABSTRACT METHOD - "subclasses must implement this"
    public abstract String getRole();
    
    // CONCRETE METHOD - "shared implementation"
    public String introduce() {
        return String.format("Hi, I'm %s, a %s, age %d", name, getRole(), age);
    }
    
    // GETTER/SETTER PATTERN - "encapsulation in action"
    public String getName() { return name; }
    public int getAge() { return age; }
    
    // OVERRIDING toString() - "every object inherits from Object class"
    @Override
    public String toString() {
        return String.format("%s(%s, %d)", getClass().getSimpleName(), name, age);
    }
}

// INTERFACE - "contract for behavior, supports multiple inheritance"
interface Gradeable {
    void addGrade(double grade);          // "implicitly public and abstract"
    double calculateGPA();
    List<Double> getGrades();
    
    // DEFAULT METHOD - "interface methods with implementation (Java 8+)"
    default boolean isHonorRoll() {
        return calculateGPA() >= 3.5;     // "default behavior"
    }
    
    // STATIC METHOD IN INTERFACE - "utility method"
    static String gradeToLetter(double grade) {
        if (grade >= 90) return "A";
        if (grade >= 80) return "B";
        if (grade >= 70) return "C";
        if (grade >= 60) return "D";
        return "F";
    }
}

// CONCRETE CLASS - "extends abstract class, implements interface"
class Student extends Person implements Gradeable, Comparable<Student> {
    private List<Double> grades;          // "private for encapsulation"
    private String major;
    private boolean isEnrolled;
    
    // CONSTRUCTOR - "initializes object state"
    public Student(String name, int age, String major) {
        super(name, age);                 // "call parent constructor"
        this.major = major;
        this.grades = new ArrayList<>();  // "composition - has-a relationship"
        this.isEnrolled = true;
    }
    
    // IMPLEMENTING ABSTRACT METHOD
    @Override
    public String getRole() {
        return "Student majoring in " + major;
    }
    
    // IMPLEMENTING INTERFACE METHODS
    @Override
    public void addGrade(double grade) {
        if (grade >= 0 && grade <= 100) {
            grades.add(grade);
        } else {
            throw new IllegalArgumentException("Grade must be between 0 and 100");
        }
    }
    
    @Override
    public double calculateGPA() {
        if (grades.isEmpty()) return 0.0;
        
        return grades.stream()             // "stream API for functional programming"
                .mapToDouble(grade -> convertToGPA(grade))
                .average()
                .orElse(0.0);
    }
    
    @Override
    public List<Double> getGrades() {
        return new ArrayList<>(grades);    // "defensive copy to maintain encapsulation"
    }
    
    // PRIVATE HELPER METHOD - "internal implementation detail"
    private double convertToGPA(double grade) {
        if (grade >= 90) return 4.0;
        if (grade >= 80) return 3.0;
        if (grade >= 70) return 2.0;
        if (grade >= 60) return 1.0;
        return 0.0;
    }
    
    // IMPLEMENTING Comparable INTERFACE
    @Override
    public int compareTo(Student other) {
        // "natural ordering by GPA, then by name"
        int gpaComparison = Double.compare(this.calculateGPA(), other.calculateGPA());
        if (gpaComparison != 0) return -gpaComparison;  // "higher GPA first"
        return this.name.compareTo(other.name);
    }
    
    // GETTER METHODS
    public String getMajor() { return major; }
    public boolean isEnrolled() { return isEnrolled; }
}

// INSTRUCTOR CLASS - "another concrete implementation"
class Instructor extends Person {
    private String department;
    private List<String> coursesTeaching;
    private double salary;
    
    public Instructor(String name, int age, String department, double salary) {
        super(name, age);
        this.department = department;
        this.salary = salary;
        this.coursesTeaching = new ArrayList<>();
    }
    
    @Override
    public String getRole() {
        return "Instructor in " + department;
    }
    
    public void assignCourse(String course) {
        coursesTeaching.add(course);
    }
    
    public List<String> getCoursesTeaching() {
        return new ArrayList<>(coursesTeaching);
    }
    
    public String getDepartment() { return department; }
}

// ==============================================================================
// SECTION 2: ENUMS AND NESTED CLASSES
// ==============================================================================

// ENUM - "special class for constants with behavior"
enum Grade {
    A(4.0, 90, 100),
    B(3.0, 80, 89),
    C(2.0, 70, 79),
    D(1.0, 60, 69),
    F(0.0, 0, 59);
    
    private final double gpaValue;        // "enum can have fields"
    private final int minScore;
    private final int maxScore;
    
    // ENUM CONSTRUCTOR - "private by default"
    Grade(double gpaValue, int minScore, int maxScore) {
        this.gpaValue = gpaValue;
        this.minScore = minScore;
        this.maxScore = maxScore;
    }
    
    // ENUM METHODS
    public double getGpaValue() { return gpaValue; }
    
    public static Grade fromScore(int score) {
        for (Grade grade : Grade.values()) {  // "values() returns all enum constants"
            if (score >= grade.minScore && score <= grade.maxScore) {
                return grade;
            }
        }
        throw new IllegalArgumentException("Invalid score: " + score);
    }
    
    // OVERRIDING toString
    @Override
    public String toString() {
        return String.format("%s (%.1f GPA)", name(), gpaValue);
    }
}

// CLASS WITH NESTED CLASSES - "organizational tool"
class University {
    private String name;
    private List<Student> students;
    private List<Instructor> instructors;
    
    public University(String name) {
        this.name = name;
        this.students = new ArrayList<>();
        this.instructors = new ArrayList<>();
    }
    
    // STATIC NESTED CLASS - "doesn't need outer class instance"
    public static class Statistics {
        public static double calculateAverageGPA(List<Student> students) {
            return students.stream()
                    .mapToDouble(Student::calculateGPA)  // "method reference"
                    .average()
                    .orElse(0.0);
        }
        
        public static long countHonorStudents(List<Student> students) {
            return students.stream()
                    .filter(Student::isHonorRoll)       // "method reference with interface"
                    .count();
        }
    }
    
    // INNER CLASS - "has access to outer class instance"
    public class RegistrationSystem {
        public void enrollStudent(Student student) {
            students.add(student);
            System.out.println(student.getName() + " enrolled at " + University.this.name);
        }
        
        public void printUniversityStats() {
            System.out.println("\n=== " + name + " Statistics ===");
            System.out.println("Total students: " + students.size());
            System.out.println("Total instructors: " + instructors.size());
            System.out.println("Average GPA: " + 
                String.format("%.2f", Statistics.calculateAverageGPA(students)));
            System.out.println("Honor students: " + Statistics.countHonorStudents(students));
        }
    }
    
    // FACTORY METHOD PATTERN - "creational design pattern"
    public static University createWithSampleData(String name) {
        University uni = new University(name);
        
        // Add sample students
        Student alice = new Student("Alice Johnson", 20, "Computer Science");
        alice.addGrade(95);
        alice.addGrade(88);
        alice.addGrade(92);
        
        Student bob = new Student("Bob Smith", 22, "Mathematics");
        bob.addGrade(85);
        bob.addGrade(78);
        bob.addGrade(90);
        
        uni.students.add(alice);
        uni.students.add(bob);
        
        // Add sample instructors
        Instructor prof = new Instructor("Dr. Wilson", 45, "Computer Science", 75000);
        prof.assignCourse("Data Structures");
        prof.assignCourse("Algorithms");
        
        uni.instructors.add(prof);
        
        return uni;
    }
    
    public List<Student> getStudents() { return new ArrayList<>(students); }
    public List<Instructor> getInstructors() { return new ArrayList<>(instructors); }
    public String getName() { return name; }
}

// ==============================================================================
// SECTION 3: EXCEPTION HANDLING - TRY-CATCH-FINALLY
// ==============================================================================

/*
 * JAVA'S EXCEPTION HANDLING:
 * - Checked exceptions must be caught or declared
 * - Unchecked exceptions (RuntimeException) are optional to catch
 * - try-catch-finally blocks for cleanup
 * - "Java forces you to handle exceptions explicitly"
 */

// CUSTOM EXCEPTION CLASS
class GradingException extends Exception {
    public GradingException(String message) {
        super(message);
    }
    
    public GradingException(String message, Throwable cause) {
        super(message, cause);
    }
}

class GradeCalculator {
    
    // METHOD THAT THROWS CHECKED EXCEPTION
    public static double calculateWeightedGPA(Map<String, Double> courseGrades, 
                                            Map<String, Integer> courseCredits) 
            throws GradingException {
        
        if (courseGrades.isEmpty()) {
            throw new GradingException("No grades provided for GPA calculation");
        }
        
        double totalPoints = 0.0;
        int totalCredits = 0;
        
        for (Map.Entry<String, Double> entry : courseGrades.entrySet()) {
            String course = entry.getKey();
            Double grade = entry.getValue();
            
            if (grade == null || grade < 0 || grade > 100) {
                throw new GradingException("Invalid grade for course: " + course);
            }
            
            Integer credits = courseCredits.get(course);
            if (credits == null) {
                throw new GradingException("No credit information for course: " + course);
            }
            
            totalPoints += convertToGPA(grade) * credits;
            totalCredits += credits;
        }
        
        return totalCredits > 0 ? totalPoints / totalCredits : 0.0;
    }
    
    private static double convertToGPA(double grade) {
        return Grade.fromScore((int) grade).getGpaValue();
    }
}

// ==============================================================================
// SECTION 4: COLLECTIONS FRAMEWORK
// ==============================================================================

class CollectionsDemo {
    
    public static void demonstrateCollections() {
        System.out.println("\n=== Java Collections Framework ===");
        
        // LIST - "ordered collection, allows duplicates"
        List<String> courses = new ArrayList<>();
        courses.add("Data Structures");
        courses.add("Algorithms");
        courses.add("Database Systems");
        courses.add("Algorithms");  // "duplicates allowed"
        
        System.out.println("Courses list: " + courses);
        System.out.println("Course at index 1: " + courses.get(1));
        
        // SET - "no duplicates allowed"
        Set<String> uniqueCourses = new HashSet<>(courses);
        System.out.println("Unique courses: " + uniqueCourses);
        
        // MAP - "key-value pairs"
        Map<String, Integer> courseDifficulty = new HashMap<>();
        courseDifficulty.put("Data Structures", 8);
        courseDifficulty.put("Algorithms", 9);
        courseDifficulty.put("Database Systems", 6);
        
        System.out.println("Course difficulty ratings:");
        courseDifficulty.forEach((course, difficulty) -> 
            System.out.println("  " + course + ": " + difficulty + "/10"));
        
        // QUEUE - "FIFO data structure"
        Queue<String> studentQueue = new LinkedList<>();
        studentQueue.offer("Alice");     // "add to rear"
        studentQueue.offer("Bob");
        studentQueue.offer("Charlie");
        
        System.out.println("Students in queue: " + studentQueue);
        System.out.println("Next student: " + studentQueue.poll());  // "remove from front"
        System.out.println("Queue after poll: " + studentQueue);
        
        // PRIORITY QUEUE - "elements ordered by priority"
        PriorityQueue<Student> honorRoll = new PriorityQueue<>();
        Student alice = new Student("Alice", 20, "CS");
        alice.addGrade(95);
        alice.addGrade(90);
        
        Student bob = new Student("Bob", 22, "Math");
        bob.addGrade(85);
        bob.addGrade(80);
        
        honorRoll.offer(alice);
        honorRoll.offer(bob);
        
        System.out.println("Honor roll (ordered by GPA):");
        while (!honorRoll.isEmpty()) {
            Student student = honorRoll.poll();
            System.out.println("  " + student.getName() + " - GPA: " + 
                String.format("%.2f", student.calculateGPA()));
        }
    }
}

// ==============================================================================
// SECTION 5: GENERICS - TYPE SAFETY
// ==============================================================================

/*
 * JAVA GENERICS:
 * - Compile-time type safety
 * - Eliminate casting
 * - Enable generic algorithms
 * - "Generics prevent ClassCastException at runtime"
 */

// GENERIC CLASS
class Container<T> {
    private List<T> items;
    
    public Container() {
        this.items = new ArrayList<>();
    }
    
    public void add(T item) {
        items.add(item);
    }
    
    public T get(int index) {
        return items.get(index);
    }
    
    public int size() {
        return items.size();
    }
    
    // GENERIC METHOD
    public <U> List<U> transform(Function<T, U> transformer) {
        return items.stream()
                .map(transformer)
                .collect(Collectors.toList());
    }
    
    // BOUNDED TYPE PARAMETER
    public static <T extends Comparable<T>> T findMax(List<T> list) {
        if (list.isEmpty()) return null;
        
        T max = list.get(0);
        for (T item : list) {
            if (item.compareTo(max) > 0) {
                max = item;
            }
        }
        return max;
    }
    
    @Override
    public String toString() {
        return "Container" + items;
    }
}

// GENERIC INTERFACE
interface Repository<T, ID> {
    void save(T entity);
    Optional<T> findById(ID id);
    List<T> findAll();
    void delete(ID id);
}

// IMPLEMENTATION OF GENERIC INTERFACE
class StudentRepository implements Repository<Student, String> {
    private Map<String, Student> students = new HashMap<>();
    
    @Override
    public void save(Student student) {
        students.put(student.getName(), student);
    }
    
    @Override
    public Optional<Student> findById(String name) {
        return Optional.ofNullable(students.get(name));
    }
    
    @Override
    public List<Student> findAll() {
        return new ArrayList<>(students.values());
    }
    
    @Override
    public void delete(String name) {
        students.remove(name);
    }
}

// ==============================================================================
// SECTION 6: FUNCTIONAL PROGRAMMING (JAVA 8+)
// ==============================================================================

class FunctionalProgrammingDemo {
    
    public static void demonstrateLambdas() {
        System.out.println("\n=== Functional Programming with Lambdas ===");
        
        List<Student> students = createSampleStudents();
        
        // LAMBDA EXPRESSIONS - "anonymous functions"
        System.out.println("Honor roll students:");
        students.stream()
                .filter(student -> student.calculateGPA() >= 3.5)  // "lambda expression"
                .forEach(student -> System.out.println("  " + student.getName()));
        
        // METHOD REFERENCES - "shorthand for lambdas"
        System.out.println("\nAll students (method reference):");
        students.stream()
                .map(Student::getName)          // "method reference"
                .forEach(System.out::println);  // "method reference"
        
        // COLLECTORS - "terminal operations for streams"
        Map<String, List<Student>> studentsByMajor = students.stream()
                .collect(Collectors.groupingBy(Student::getMajor));
        
        System.out.println("\nStudents grouped by major:");
        studentsByMajor.forEach((major, majorStudents) -> {
            System.out.println("  " + major + ": " + 
                majorStudents.stream().map(Student::getName).collect(Collectors.toList()));
        });
        
        // OPTIONAL - "null-safe value container"
        Optional<Student> topStudent = students.stream()
                .max(Comparator.comparing(Student::calculateGPA));
        
        topStudent.ifPresent(student -> 
            System.out.println("Top student: " + student.getName() + 
                " (GPA: " + String.format("%.2f", student.calculateGPA()) + ")"));
        
        // FUNCTIONAL INTERFACES
        demonstrateFunctionalInterfaces(students);
    }
    
    private static void demonstrateFunctionalInterfaces(List<Student> students) {
        System.out.println("\n--- Functional Interfaces ---");
        
        // PREDICATE - "function that returns boolean"
        Predicate<Student> isHonorStudent = student -> student.calculateGPA() >= 3.5;
        
        // FUNCTION - "function that transforms input to output"
        Function<Student, String> studentSummary = student -> 
            student.getName() + " (" + String.format("%.1f GPA", student.calculateGPA()) + ")";
        
        // CONSUMER - "function that accepts input and returns void"
        Consumer<Student> printStudent = student -> 
            System.out.println("  Student: " + studentSummary.apply(student));
        
        // SUPPLIER - "function that supplies a value"
        Supplier<Student> defaultStudent = () -> new Student("Default Student", 18, "Undeclared");
        
        System.out.println("Using functional interfaces:");
        students.stream()
                .filter(isHonorStudent)        // "Predicate"
                .forEach(printStudent);        // "Consumer"
        
        System.out.println("Default student: " + defaultStudent.get().getName());
    }
    
    private static List<Student> createSampleStudents() {
        List<Student> students = new ArrayList<>();
        
        Student alice = new Student("Alice", 20, "Computer Science");
        alice.addGrade(95); alice.addGrade(88); alice.addGrade(92);
        students.add(alice);
        
        Student bob = new Student("Bob", 22, "Mathematics");
        bob.addGrade(78); bob.addGrade(85); bob.addGrade(80);
        students.add(bob);
        
        Student charlie = new Student("Charlie", 19, "Computer Science");
        charlie.addGrade(90); charlie.addGrade(93); charlie.addGrade(87);
        students.add(charlie);
        
        return students;
    }
}

// ==============================================================================
// SECTION 7: MULTITHREADING AND CONCURRENCY
// ==============================================================================

class ConcurrencyDemo {
    
    public static void demonstrateThreads() {
        System.out.println("\n=== Multithreading and Concurrency ===");
        
        // RUNNABLE INTERFACE - "task to be executed by thread"
        Runnable task1 = () -> {
            for (int i = 1; i <= 5; i++) {
                System.out.println("Task 1 - Count: " + i);
                try {
                    Thread.sleep(100);  // "simulate work"
                } catch (InterruptedException e) {
                    Thread.currentThread().interrupt();
                    return;
                }
            }
        };
        
        // CREATING AND STARTING THREADS
        Thread thread1 = new Thread(task1, "Worker-1");
        Thread thread2 = new Thread(() -> {
            for (int i = 1; i <= 5; i++) {
                System.out.println("Task 2 - Count: " + i);
                try {
                    Thread.sleep(150);
                } catch (InterruptedException e) {
                    Thread.currentThread().interrupt();
                    return;
                }
            }
        }, "Worker-2");
        
        thread1.start();
        thread2.start();
        
        // WAIT FOR THREADS TO COMPLETE
        try {
            thread1.join();  // "wait for thread1 to finish"
            thread2.join();  // "wait for thread2 to finish"
        } catch (InterruptedException e) {
            Thread.currentThread().interrupt();
        }
        
        System.out.println("All threads completed!");
        
        // EXECUTOR SERVICE - "high-level thread management"
        demonstrateExecutorService();
    }
    
    private static void demonstrateExecutorService() {
        System.out.println("\n--- ExecutorService Demo ---");
        
        ExecutorService executor = Executors.newFixedThreadPool(3);
        
        // SUBMIT CALLABLE TASKS - "tasks that return values"
        List<Future<String>> futures = new ArrayList<>();
        
        for (int i = 1; i <= 5; i++) {
            final int taskNumber = i;
            Future<String> future = executor.submit(() -> {
                Thread.sleep(100 * taskNumber);  // "simulate different work times"
                return "Task " + taskNumber + " completed by " + Thread.currentThread().getName();
            });
            futures.add(future);
        }
        
        // COLLECT RESULTS
        System.out.println("Task results:");
        for (Future<String> future : futures) {
            try {
                String result = future.get();  // "blocking call to get result"
                System.out.println("  " + result);
            } catch (InterruptedException | ExecutionException e) {
                System.err.println("Task failed: " + e.getMessage());
            }
        }
        
        executor.shutdown();  // "shutdown executor service"
        try {
            if (!executor.awaitTermination(5, TimeUnit.SECONDS)) {
                executor.shutdownNow();  // "force shutdown if tasks don't complete"
            }
        } catch (InterruptedException e) {
            executor.shutdownNow();
        }
    }
}

// ==============================================================================
// SECTION 8: FILE I/O AND NIO.2
// ==============================================================================

class FileIODemo {
    
    public static void demonstrateFileOperations() {
        System.out.println("\n=== File I/O Operations ===");
        
        try {
            // WRITE TO FILE - "traditional approach"
            String filename = "students.txt";
            List<String> lines = Arrays.asList(
                "Alice Johnson,Computer Science,20",
                "Bob Smith,Mathematics,22",
                "Charlie Brown,Physics,19"
            );
            
            Files.write(Paths.get(filename), lines);
            System.out.println("Data written to " + filename);
            
            // READ FROM FILE
            List<String> readLines = Files.readAllLines(Paths.get(filename));
            System.out.println("File contents:");
            readLines.forEach(line -> System.out.println("  " + line));
            
            // STREAM API WITH FILES - "functional approach"
            System.out.println("\nParsed student data:");
            Files.lines(Paths.get(filename))
                    .map(line -> line.split(","))
                    .filter(parts -> parts.length == 3)
                    .forEach(parts -> System.out.println(
                        "  Name: " + parts[0] + ", Major: " + parts[1] + ", Age: " + parts[2]));
            
            // BUFFERED WRITER - "efficient writing"
            try (BufferedWriter writer = Files.newBufferedWriter(Paths.get("output.txt"))) {
                writer.write("Java File I/O Demo\n");
                writer.write("===================\n");
                writer.write("This file was created using BufferedWriter.\n");
            }
            
            System.out.println("Output file created successfully!");
            
        } catch (IOException e) {
            System.err.println("File operation failed: " + e.getMessage());
        }
    }
}

// ==============================================================================
// SECTION 9: ANNOTATIONS AND REFLECTION
// ==============================================================================

// CUSTOM ANNOTATIONS
@interface StudentInfo {
    String value();
    int expectedGradYear() default 2024;
}

@interface GradeWeight {
    double value() default 1.0;
}

class AnnotatedStudent extends Student {
    
    @StudentInfo(value = "Honors Program", expectedGradYear = 2025)
    public AnnotatedStudent(String name, int age, String major) {
        super(name, age, major);
    }
    
    @GradeWeight(1.5)  // "weighted assignment"
    public void addWeightedGrade(double grade) {
        super.addGrade(grade);
    }
}

class ReflectionDemo {
    
    public static void demonstrateReflection() {
        System.out.println("\n=== Annotations and Reflection ===");
        
        AnnotatedStudent student = new AnnotatedStudent("Alice", 20, "Computer Science");
        Class<?> clazz = student.getClass();
        
        System.out.println("Class name: " + clazz.getSimpleName());
        System.out.println("Package: " + clazz.getPackage().getName());
        
        // EXAMINE CONSTRUCTORS
        System.out.println("\nConstructors:");
        for (var constructor : clazz.getConstructors()) {
            if (constructor.isAnnotationPresent(StudentInfo.class)) {
                StudentInfo info = constructor.getAnnotation(StudentInfo.class);
                System.out.println("  Constructor with StudentInfo: " + info.value() + 
                    ", Grad Year: " + info.expectedGradYear());
            }
        }
        
        // EXAMINE METHODS
        System.out.println("\nMethods:");
        for (var method : clazz.getMethods()) {
            if (method.isAnnotationPresent(GradeWeight.class)) {
                GradeWeight weight = method.getAnnotation(GradeWeight.class);
                System.out.println("  Method: " + method.getName() + 
                    ", Weight: " + weight.value());
            }
        }
    }
}

// ==============================================================================
// MAIN CLASS - BRINGING EVERYTHING TOGETHER
// ==============================================================================

public class Main {
    
    public static void main(String[] args) {
        System.out.println("☕ === JAVA PROGRAMMING STUDY GUIDE === ☕");
        System.out.println("\"Write Once, Run Anywhere\" - Platform Independence!\n");
        
        try {
            // DEMONSTRATE OBJECT-ORIENTED PROGRAMMING
            demonstrateOOP();
            
            // DEMONSTRATE EXCEPTION HANDLING
            demonstrateExceptionHandling();
            
            // DEMONSTRATE COLLECTIONS
            CollectionsDemo.demonstrateCollections();
            
            // DEMONSTRATE GENERICS
            demonstrateGenerics();
            
            // DEMONSTRATE FUNCTIONAL PROGRAMMING
            FunctionalProgrammingDemo.demonstrateLambdas();
            
            // DEMONSTRATE CONCURRENCY
            ConcurrencyDemo.demonstrateThreads();
            
            // DEMONSTRATE FILE I/O
            FileIODemo.demonstrateFileOperations();
            
            // DEMONSTRATE REFLECTION
            ReflectionDemo.demonstrateReflection();
            
        } catch (Exception e) {
            System.err.println("An error occurred: " + e.getMessage());
            e.printStackTrace();
        }
        
        System.out.println("\n🎉 === JAVA STUDY GUIDE COMPLETE! === 🎉");
        System.out.println("☕ Java advantages: Platform independence + Rich ecosystem + Enterprise ready! ☕");
        System.out.println("Perfect for large-scale applications and enterprise development!");
    }
    
    private static void demonstrateOOP() {
        System.out.println("=== Object-Oriented Programming ===");
        
        // CREATE UNIVERSITY WITH SAMPLE DATA
        University university = University.createWithSampleData("Tech University");
        
        // USE INNER CLASS
        University.RegistrationSystem registration = university.new RegistrationSystem();
        
        Student newStudent = new Student("Diana Prince", 21, "Physics");
        newStudent.addGrade(88);
        newStudent.addGrade(94);
        newStudent.addGrade(91);
        
        registration.enrollStudent(newStudent);
        registration.printUniversityStats();
        
        // DEMONSTRATE POLYMORPHISM
        System.out.println("\n--- Polymorphism Demo ---");
        List<Person> people = Arrays.asList(
            new Student("John Doe", 19, "Engineering"),
            new Instructor("Prof. Smith", 50, "Computer Science", 80000)
        );
        
        for (Person person : people) {
            System.out.println(person.introduce());  // "polymorphic method call"
        }
        
        // DEMONSTRATE SORTING WITH COMPARABLE
        List<Student> students = university.getStudents();
        Collections.sort(students);  // "uses Comparable.compareTo()"
        
        System.out.println("\nStudents sorted by GPA:");
        students.forEach(student -> 
            System.out.println("  " + student.getName() + " - GPA: " + 
                String.format("%.2f", student.calculateGPA())));
    }
    
    private static void demonstrateExceptionHandling() {
        System.out.println("\n=== Exception Handling ===");
        
        Map<String, Double> grades = new HashMap<>();
        grades.put("Data Structures", 85.0);
        grades.put("Algorithms", 92.0);
        grades.put("Database", 78.0);
        
        Map<String, Integer> credits = new HashMap<>();
        credits.put("Data Structures", 4);
        credits.put("Algorithms", 3);
        credits.put("Database", 3);
        
        try {
            double gpa = GradeCalculator.calculateWeightedGPA(grades, credits);
            System.out.println("Weighted GPA: " + String.format("%.2f", gpa));
            
            // DEMONSTRATE EXCEPTION
            grades.put("Invalid Course", -50.0);  // "invalid grade"
            GradeCalculator.calculateWeightedGPA(grades, credits);
            
        } catch (GradingException e) {
            System.out.println("Grading error caught: " + e.getMessage());
        } finally {
            System.out.println("GPA calculation attempt completed.");
        }
        
        // TRY-WITH-RESOURCES - "automatic resource management"
        System.out.println("\n--- Try-with-resources ---");
        try (Scanner scanner = new Scanner("Line 1\nLine 2\nLine 3")) {
            while (scanner.hasNextLine()) {
                System.out.println("  Read: " + scanner.nextLine());
            }
        }  // "scanner automatically closed here"
    }
    
    private static void demonstrateGenerics() {
        System.out.println("\n=== Generics ===");
        
        Container<String> stringContainer = new Container<>();
        stringContainer.add("Java");
        stringContainer.add("Python");
        stringContainer.add("Rust");
        
        System.out.println("String container: " + stringContainer);
        
        // GENERIC METHOD USAGE
        List<Integer> lengths = stringContainer.transform(String::length);
        System.out.println("String lengths: " + lengths);
        
        // BOUNDED GENERICS
        List<Integer> numbers = Arrays.asList(3, 1, 4, 1, 5, 9, 2, 6);
        Integer max = Container.findMax(numbers);
        System.out.println("Maximum number: " + max);
        
        // GENERIC REPOSITORY
        StudentRepository repo = new StudentRepository();
        Student student = new Student("Test Student", 20, "CS");
        repo.save(student);
        
        Optional<Student> found = repo.findById("Test Student");
        found.ifPresent(s -> System.out.println("Found student: " + s.getName()));
    }
}

/*
JAVA vs OTHER LANGUAGES COMPARISON:

MEMORY MANAGEMENT:
C:      Manual malloc/free, segfaults possible
C++:    RAII + smart pointers, complex ownership
Rust:   Ownership system, compile-time safety
Python: Garbage collection, automatic but slower
Java:   Garbage collection, automatic and optimized

OBJECT-ORIENTED PROGRAMMING:
C:      Procedural only, no built-in OOP
C++:    Multi-paradigm, complex inheritance
Rust:   Trait-based, no traditional inheritance
Python: OOP with duck typing, very flexible
Java:   Pure OOP, single inheritance + interfaces

TYPE SYSTEM:
C:      Weak typing, manual type checking
C++:    Strong static typing, template complexity
Rust:   Strong static with excellent inference
Python: Dynamic typing, runtime type errors
Java:   Strong static typing with generics

PLATFORM INDEPENDENCE:
C:      Platform-specific compilation
C++:    Platform-specific compilation
Rust:   Cross-compilation support
Python: Interpreted, platform-independent bytecode
Java:   "Write Once, Run Anywhere" JVM bytecode

ERROR HANDLING:
C:      Return codes, easy to ignore
C++:    Exceptions with RAII cleanup
Rust:   Result/Option types, compile-time safety
Python: Exceptions with automatic cleanup
Java:   Checked/unchecked exceptions, mandatory handling

PERFORMANCE:
C:      Maximum performance, direct control
C++:    High performance with abstractions
Rust:   Zero-cost abstractions, very fast
Python: Slower due to interpretation
Java:   Fast with JIT compilation, GC overhead

ECOSYSTEM:
C:      Minimal standard library
C++:    Growing standard library
Rust:   Modern package manager (Cargo)
Python: Huge standard library + PyPI
Java:   Massive standard library + Maven/Gradle

CONCURRENCY:
C:      Manual thread management
C++:    Threading libraries, complex synchronization
Rust:   Compile-time data race prevention
Python: GIL limits true parallelism
Java:   Rich threading API, synchronized keyword

LEARNING CURVE:
C:      Moderate, dangerous pitfalls
C++:    Very steep, many complex features
Rust:   Steep but prevents many bug classes
Python: Gentle, beginner-friendly
Java:   Moderate, verbose but explicit
*/

/*
JAVA PROGRAMMER VOCABULARY:

- "JVM" - Java Virtual Machine, runs bytecode
- "Bytecode" - Platform-independent compiled Java code
- "JAR" - Java ARchive, package format for applications
- "Classpath" - Path where JVM looks for class files
- "Package" - Namespace organization for related classes
- "Import" - Include classes from other packages
- "Access modifier" - public, private, protected, package-private
- "Inheritance" - IS-A relationship between classes
- "Composition" - HAS-A relationship between classes
- "Polymorphism" - Same interface, different implementations
- "Method overloading" - Same method name, different parameters
- "Method overriding" - Subclass provides specific implementation
- "Abstract class" - Cannot be instantiated, template for subclasses
- "Interface" - Contract for classes to implement
- "Encapsulation" - Hiding internal implementation details
- "Getter/Setter" - Methods to access private fields
- "Constructor" - Special method for object initialization
- "Finalizer" - Method called during garbage collection
- "Static" - Belongs to class, not instance
- "Final" - Cannot be modified/overridden
- "Synchronized" - Thread-safe method or block
- "Volatile" - Variable visible across threads
- "Lambda expression" - Anonymous function (Java 8+)
- "Stream API" - Functional-style operations on collections
- "Optional" - Container for potentially null values
- "Generic" - Type parameterization for type safety
- "Wildcard" - ? in generics for flexible type bounds
- "Annotation" - Metadata attached to code elements
- "Reflection" - Runtime inspection and manipulation of classes
- "Serialization" - Converting objects to byte streams
- "Maven/Gradle" - Build tools and dependency management
- "Spring Framework" - Enterprise application framework
- "JPA" - Java Persistence API for database operations
*/