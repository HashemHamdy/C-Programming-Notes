/* ============================================================
   COMPLETE C LANGUAGE GUIDE — EVERYTHING IN ONE FILE
   All 45 topics from the reference table
   Every line is explained. Read top to bottom.
   ============================================================ */

/* ==========================
   HEADERS — Include all libraries we'll use
   ========================== */

#include <stdio.h>      // Standard I/O — printf, scanf, fgets, FILE, fopen
#include <stdlib.h>     // Standard Library — malloc, free, atoi, exit, rand
#include <string.h>     // String Library — strlen, strcpy, strcmp, strcat
#include <ctype.h>      // Character Library — isalpha, toupper, isdigit
#include <math.h>       // Math Library — sqrt, pow, sin, cos, abs (link with -lm)
#include <time.h>       // Time Library — time, clock, difftime, CLOCKS_PER_SEC
#include <stdarg.h>     // Variable Arguments — lets functions accept ... like printf
#include <stdbool.h>    // Boolean Library — bool, true, false (C99 and later)
#include <assert.h>     // Debugging — assert() macro for testing conditions
#include <limits.h>     // Type Limits — INT_MAX, INT_MIN, CHAR_BIT
#include <float.h>      // Float Limits — FLT_MAX, DBL_EPSILON

/* ==========================
   PREPROCESSOR DIRECTIVES — Processed BEFORE compilation
   ========================== */

#define PI 3.14159265359                    // Constant — replaced everywhere before compiling
#define MAX_SIZE 100                        // Another constant
#define SQUARE(x) ((x) * (x))              // Macro function — like inline function
                                            // Parentheses prevent bugs!

/* Conditional compilation flag */
#define DEBUG                               // Define DEBUG flag for debug mode

/* Header guards example (for multi-file projects) */
#ifndef MY_HEADER_H                         // If not already defined
#define MY_HEADER_H                         // Define it now
// ... header content would go here ...
#endif                                      // End of header guard

/* ==========================
   FUNCTION PROTOTYPES — Tell compiler functions exist
   ========================== */

int add(int a, int b);                      // Takes 2 ints, returns int
void greet(char name[]);                    // Takes string, returns nothing
void try_change(int x);                     // Pass by value (copy)
void real_change(int *p);                   // Pass by pointer (modifies original)
int factorial(int n);                       // Recursive function
int fibonacci(int n);                       // Another recursive function
void print_array(int *arr, int size);       // Takes pointer to array
void move_point(struct Point *p, float dx, float dy);  // Takes struct pointer
void print_point(struct Point *p);          // Takes struct pointer
char* good_greeting(const char *name);      // Returns dynamically allocated string
int calculate(int x, int y, int (*operation)(int, int));  // Takes function pointer
int subtract(int a, int b);                 // For function pointer example
struct Node* insert_front(struct Node *head, int value);  // Linked list
void print_list(struct Node *head);         // Print linked list
void free_list(struct Node *head);          // Free linked list
void print_numbers(int count, ...);         // Variable arguments function

/* ==========================
   STRUCT DEFINITIONS
   ========================== */

typedef struct {
    float x;                                // X coordinate
    float y;                                // Y coordinate
} Point;                                    // Now 'Point' is a type name

typedef struct {
    char name[50];                          // Member: string for name
    int age;                                // Member: integer for age
    float gpa;                              // Member: float for GPA
} Student;                                  // Now 'Student' is a type name

typedef struct Node {
    int data;                               // Data stored in this node
    struct Node *next;                      // Pointer to next node
} Node;                                     // Linked list node

/* ==========================
   ENUM DEFINITIONS
   ========================== */

typedef enum {
    MONDAY = 0,                             // 0
    TUESDAY,                                // 1 (auto-increment)
    WEDNESDAY,                              // 2
    THURSDAY,                               // 3
    FRIDAY,                                 // 4
    SATURDAY,                               // 5
    SUNDAY                                  // 6
} Day;

typedef enum {
    RED = 1,                                // Start at 1 instead of 0
    GREEN = 2,
    BLUE = 4                                // Can skip values
} Color;

typedef enum {
    NORTH,                                  // 0
    EAST,                                   // 1
    SOUTH,                                  // 2
    WEST                                    // 3
} Direction;

/* ==========================
   UNION DEFINITIONS
   ========================== */

typedef union {
    int i;                                  // 4 bytes
    float f;                                // 4 bytes
    char c;                                 // 1 byte
} Data;                                     // Total size: 4 bytes (largest member)

/* ==========================
   MAIN FUNCTION — Program starts here
   ========================== */

int main(int argc, char *argv[]) {          // argc = argument count, argv = argument vector
                                            // argv[0] is program name

    /* ==========================
       SECTION 1: COMMAND LINE ARGUMENTS
       ========================== */

    printf("Program name: %s\n", argv[0]);  // Always the program name
    printf("Number of arguments: %d\n", argc);  // How many args were passed

    for (int i = 0; i < argc; i++) {        // Loop through all arguments
        printf("argv[%d] = %s\n", i, argv[i]);  // Print each one
    }
    // Example: ./program Alice 25
    // argv[0] = "./program", argv[1] = "Alice", argv[2] = "25", argc = 3

    /* Convert string argument to int */
    if (argc >= 3) {                        // Check if enough arguments
        int age = atoi(argv[2]);            // "25" → 25 (string to int)
        printf("Age from args: %d\n", age);
    }

    /* ==========================
       SECTION 2: VARIABLES & DATA TYPES
       ========================== */

    int age = 25;                           // Integer — whole number, 4 bytes, starts at 25
    float price = 9.99f;                    // Float — decimal number, 4 bytes, 'f' marks it float
    double pi_val = 3.14159265;             // Double — more precise decimal, 8 bytes
    char grade = 'A';                       // Char — single character, 1 byte, use SINGLE quotes
    bool is_student = true;                 // Boolean — true or false (from stdbool.h)

    age = 26;                               // Change value later — no type keyword needed

    /* Type limits from limits.h and float.h */
    printf("Max int: %d\n", INT_MAX);       // Largest possible int value
    printf("Min int: %d\n", INT_MIN);       // Smallest possible int value
    printf("Max float: %f\n", FLT_MAX);     // Largest possible float value
    printf("Double epsilon: %e\n", DBL_EPSILON);  // Smallest difference for double

    /* ==========================
       SECTION 3: CONSTANTS
       ========================== */

    const float TAX_RATE = 0.08f;           // 'const' — cannot be changed after this line
    // TAX_RATE = 0.10;                     // ERROR! Compiler will reject this

    /* Note: #define MAX 100 is at the TOP of the file
       It is replaced by the preprocessor BEFORE compiling */

    /* ==========================
       SECTION 4: PRINTF — OUTPUT
       ========================== */

    printf("Hello World!\n");               // Print text, \n = new line
    printf("Age: %d\n", age);               // %d = integer placeholder
    printf("Price: %.2f\n", price);         // %.2f = float with 2 decimal places
    printf("Pi: %lf\n", pi_val);            // %lf = double
    printf("Grade: %c\n", grade);           // %c = single character
    printf("Name: %s\n", "Alice");          // %s = string (text)
    printf("Hex: %x\n", 255);               // %x = hexadecimal → ff
    printf("Octal: %o\n", 8);               // %o = octal → 10
    printf("Unsigned: %u\n", 42u);          // %u = unsigned int
    printf("Size: %zu\n", sizeof(int));     // %zu = size_t (from sizeof)
    printf("Address: %p\n", (void*)&age);   // %p = memory address
    printf("Percent: 100%%\n");             // %% = literal % character

    /* Format modifiers */
    printf("%10d\n", 42);                   // Right-align in 10-char field: "        42"
    printf("%-10d|\n", 42);                 // Left-align in 10-char field: "42        |"
    printf("%05d\n", 42);                   // Zero-padded: "00042"
    printf("%+d\n", 42);                    // Show + sign: "+42"
    printf("%.3f\n", 3.14159);              // 3 decimal places: "3.142"
    printf("%10.2f\n", 3.14);               // 10-wide, 2 decimals: "      3.14"

    /* ==========================
       SECTION 5: SCANF — INPUT
       ========================== */

    int input_num;                          // Declare variable to store input
    printf("Enter a number: ");             // Prompt the user
    scanf("%d", &input_num);                // Read integer. & = address of variable
                                            // WITHOUT &, scanf writes to wrong memory!

    float input_float;                      // Declare float variable
    printf("Enter decimal: ");              // Prompt
    scanf("%f", &input_float);              // Read float. %f for float in scanf

    double input_double;                    // Declare double variable
    printf("Enter precise number: ");       // Prompt
    scanf("%lf", &input_double);            // Read double. %lf for double in scanf

    long input_long;                        // Declare long variable
    printf("Enter long: ");                 // Prompt
    scanf("%ld", &input_long);              // Read long. %ld for long

    char input_name[50];                    // Array for string input
    printf("Enter name: ");                 // Prompt
    scanf("%49s", input_name);              // Read string. Max 49 chars + '\0'
                                            // NO & needed — array name IS an address

    /* Reading full lines with fgets (scanf stops at spaces!) */
    char sentence[100];                     // Buffer for a full sentence
    printf("Enter a sentence: ");           // Prompt
    fgets(sentence, sizeof(sentence), stdin);
    // fgets reads until Enter key or buffer is full
    // sizeof(sentence) = 100 — prevents overflow
    // stdin = keyboard input
    // NOTE: fgets keeps the '\n' at the end — you may want to remove it:
    size_t len = strlen(sentence);          // Get length of the string
    if (len > 0 && sentence[len-1] == '\n') {  // If last char is newline
        sentence[len-1] = '\0';             // Replace '\n' with end-of-string marker
    }

    /* ==========================
       SECTION 6: OPERATORS
       ========================== */

    int a = 10, b = 3;                      // Two integers for examples

    /* Arithmetic */
    int sum = a + b;                        // 13 — addition
    int diff = a - b;                       // 7  — subtraction
    int prod = a * b;                       // 30 — multiplication
    int quot = a / b;                       // 3  — INTEGER division (truncates!)
    int rem = a % b;                        // 1  — modulo (remainder)
    // To get decimal result: (float)a / b = 3.333...

    /* Comparison (returns 1 = true, 0 = false) */
    int is_greater = (a > b);               // 1 — true, 10 > 3
    int is_equal = (a == b);                // 0 — false, 10 != 3
    int not_equal = (a != b);               // 1 — true, 10 != 3
    int less_eq = (a <= 10);                // 1 — true, 10 <= 10

    /* Logical */
    int both = (a > 5) && (b > 5);         // 0 — AND: BOTH must be true
    int either = (a > 5) || (b > 5);       // 1 — OR: at least ONE must be true
    int flipped = !(a > 5);                 // 0 — NOT: flips true to false

    /* Increment / Decrement */
    int counter = 5;                        // Start at 5
    counter++;                              // Now 6 (same as counter = counter + 1)
    counter--;                              // Now 5 (same as counter = counter - 1)
    counter += 3;                           // Now 8 (same as counter = counter + 3)
    counter *= 2;                           // Now 16 (same as counter = counter * 2)

    /* Ternary operator — short if/else */
    int x = 20;                             // A value to test
    const char *status = (x >= 18) ? "adult" : "minor";
    // If x >= 18 → "adult", otherwise → "minor"

    /* ==========================
       SECTION 7: IF / ELSE — DECISIONS
       ========================== */

    int score = 75;                         // Student's score

    if (score >= 90) {                      // Check: is score 90 or above?
        printf("Grade: A\n");               // Runs only if score >= 90
    } else if (score >= 80) {               // If not, check: is score 80 or above?
        printf("Grade: B\n");               // Runs only if score >= 80
    } else if (score >= 70) {               // If not, check: is score 70 or above?
        printf("Grade: C\n");               // ← THIS RUNS (75 >= 70 is true)
    } else {                                // If NOTHING above was true
        printf("Grade: F\n");               // Runs as the fallback
    }

    /* ==========================
       SECTION 8: SWITCH — MULTIPLE CHOICES
       ========================== */

    int day_num = 3;                        // Day number to check

    switch (day_num) {                      // Compare 'day_num' against each case
        case 1:                             // If day_num == 1
            printf("Monday\n");
            break;                          // EXIT the switch (IMPORTANT!)
        case 2:                             // If day_num == 2
            printf("Tuesday\n");
            break;                          // Without break, it FALLS THROUGH!
        case 3:                             // If day_num == 3 ← MATCHES!
            printf("Wednesday\n");          // ← THIS RUNS
            break;                          // Stop here
        case 6:                             // If day_num == 6
        case 7:                             // If day_num == 7 (falls through from 6)
            printf("Weekend!\n");           // Both 6 and 7 print this
            break;
        default:                            // If NOTHING matched above
            printf("Unknown day\n");
            break;
    }

    /* ==========================
       SECTION 9: LOOPS
       ========================== */

    /* --- for loop: repeat N times --- */
    for (int i = 1; i <= 5; i++) {         // i starts at 1
                                            // Loop WHILE i <= 5
                                            // After each loop, i increases by 1
        printf("%d ", i);                  // Prints: 1 2 3 4 5
    }
    printf("\n");

    /* Sum of 1 to 100 */
    int sum_total = 0;                     // Start accumulator at 0
    for (int i = 1; i <= 100; i++) {       // Loop 100 times
        sum_total = sum_total + i;         // Add i to running total
    }
    printf("Sum 1-100 = %d\n", sum_total); // 5050

    /* --- while loop: repeat WHILE condition is true --- */
    int count = 1;                         // Start counter
    while (count <= 5) {                   // Keep looping while count <= 5
        printf("%d ", count);              // Print current count
        count++;                           // MUST increase or infinite loop!
    }
    printf("\n");                          // Prints: 1 2 3 4 5

    /* --- do-while: runs AT LEAST ONCE --- */
    int choice;                            // Variable for menu choice
    do {                                   // This block runs FIRST, before checking
        printf("1. Play  2. Quit\n");      // Show menu
        printf("Choice: ");
        scanf("%d", &choice);              // Get user input
    } while (choice < 1 || choice > 2);    // Repeat if invalid (not 1 or 2)

    /* --- break and continue --- */
    for (int i = 1; i <= 10; i++) {        // Loop 1 to 10
        if (i == 5) {                      // When i reaches 5
            break;                         // EXIT the loop completely
        }
        printf("%d ", i);                 // Prints: 1 2 3 4 (stops before 5)
    }
    printf("\n");

    for (int i = 1; i <= 10; i++) {        // Loop 1 to 10
        if (i % 2 == 0) {                 // If i is even (remainder is 0)
            continue;                      // SKIP to next iteration
        }
        printf("%d ", i);                 // Prints: 1 3 5 7 9 (evens skipped)
    }
    printf("\n");

    /* ==========================
       SECTION 10: ARRAYS
       ========================== */

    int nums[5];                            // Array of 5 integers (uninitialized)
    nums[0] = 10;                           // First element (index 0)
    nums[1] = 20;                           // Second element
    nums[2] = 30;                           // Third element
    nums[3] = 40;                           // Fourth element
    nums[4] = 50;                           // Fifth element (last one!)
    // nums[5] = 60;                       // ERROR! Out of bounds — only 0 to 4

    /* Initialize at declaration */
    int scores[] = {85, 90, 78, 92};       // Size auto-detected as 4

    /* Print all elements */
    for (int i = 0; i < 4; i++) {          // Loop from 0 to 3
        printf("scores[%d] = %d\n", i, scores[i]);
    }

    /* Find maximum value */
    int max = scores[0];                   // Assume first element is biggest
    for (int i = 1; i < 4; i++) {          // Check remaining elements
        if (scores[i] > max) {             // If current is bigger than max
            max = scores[i];               // Update max
        }
    }
    printf("Max score = %d\n", max);       // 92

    /* ==========================
       SECTION 11: 2D ARRAYS
       ========================== */

    int matrix[2][3] = {                   // 2 rows, 3 columns
        {1, 2, 3},                         // Row 0
        {4, 5, 6}                          // Row 1
    };
    for (int r = 0; r < 2; r++) {          // Loop through rows
        for (int c = 0; c < 3; c++) {      // Loop through columns
            printf("%d ", matrix[r][c]);   // Print element at [row][col]
        }
        printf("\n");                      // New line after each row
    }

    /* ==========================
       SECTION 12: STRINGS
       ========================== */
    /* Strings are char arrays ending with '\0' (null terminator) */

    char greeting[] = "Hello";              // 6 bytes: 'H','e','l','l','o','\0'
                                            // '\0' is added AUTOMATICALLY
    char city[20] = "Paris";               // 20 bytes, rest filled with '\0'

    printf("%s\n", greeting);              // Print whole string
    printf("%c\n", greeting[0]);           // Print single char: 'H'

    /* String functions from <string.h> */
    printf("Length: %zu\n", strlen(greeting));   // 5 (doesn't count '\0')

    char copy[50];                         // Destination buffer
    strcpy(copy, greeting);                // Copy "Hello" into copy
    printf("Copy: %s\n", copy);            // "Hello"

    strcat(copy, " World");                // Append " World" to copy
    printf("After strcat: %s\n", copy);    // "Hello World"

    /* Compare strings — NEVER use == */
    if (strcmp(greeting, "Hello") == 0) {  // strcmp returns 0 if equal
        printf("Strings match!\n");
    }
    // strcmp("apple", "banana") < 0  → apple comes first
    // strcmp("banana", "apple") > 0  → banana comes after
    // strcmp("hello", "hello") == 0  → identical

    /* SAFE versions — prevent buffer overflow */
    strncpy(copy, greeting, sizeof(copy) - 1);  // Copy at most N-1 chars
    copy[sizeof(copy) - 1] = '\0';              // Force null terminator!

    /* ==========================
       SECTION 13: FUNCTIONS
       ========================== */

    int result = add(3, 4);                // Call function, get return value (7)
    printf("3 + 4 = %d\n", result);

    greet("Alice");                         // Call void function (no return value)

    /* Pass by value vs pass by pointer */
    int num = 5;                            // Original variable
    try_change(num);                        // Passes a COPY — num stays 5
    printf("After try_change: %d\n", num); // Still 5!

    real_change(&num);                      // Passes ADDRESS — num becomes 100
    printf("After real_change: %d\n", num);// Now 100!

    /* ==========================
       SECTION 14: RECURSION
       ========================== */

    printf("5! = %d\n", factorial(5));     // 5*4*3*2*1 = 120
    printf("fib(7) = %d\n", fibonacci(7)); // 13

    /* ==========================
       SECTION 15: POINTERS — THE HEART OF C
       ========================== */

    int value = 42;                         // Regular integer variable
    int *ptr = &value;                      // ptr stores the ADDRESS of 'value'
                                            // '&' = "address of" operator
                                            // '*' in declaration = "this is a pointer"

    printf("value = %d\n", value);         // 42 — the actual value
    printf("&value = %p\n", (void*)&value);// Memory address (e.g., 0x7ffd...)
    printf("ptr = %p\n", (void*)ptr);      // Same address — ptr points to value
    printf("*ptr = %d\n", *ptr);           // 42 — '*' follows pointer to get value
                                            // This is called "dereferencing"

    *ptr = 100;                             // Change value THROUGH the pointer
    printf("value = %d\n", value);         // 100 — value changed!

    /* Pointer arithmetic */
    int arr[] = {10, 20, 30, 40, 50};      // Array of 5 ints
    int *p = arr;                           // p points to arr[0]
                                            // Array name "decays" to pointer

    printf("*p = %d\n", *p);              // 10 — arr[0]
    printf("*(p+1) = %d\n", *(p+1));      // 20 — arr[1]
    printf("*(p+2) = %d\n", *(p+2));      // 30 — arr[2]
    // arr[i] is EXACTLY the same as *(arr + i)

    p++;                                    // Move pointer to next int
    printf("*p = %d\n", *p);              // 20 — now points to arr[1]

    p += 2;                                 // Skip 2 elements forward
    printf("*p = %d\n", *p);              // 40 — now points to arr[3]

    /* const with pointers */
    int cx = 10, cy = 20;                  // Two regular ints

    const int *p1 = &cx;                   // Pointer to CONST int
    // *p1 = 30;                            // ERROR — cannot change the VALUE
    p1 = &cy;                               // OK — can change WHERE it points

    int *const p2 = &cx;                   // CONST pointer to int
    *p2 = 30;                               // OK — can change the VALUE
    // p2 = &cy;                            // ERROR — cannot change WHERE it points

    /* Double pointer (pointer to pointer) */
    int **pp = &ptr;                        // pp points to ptr (which points to value)
    printf("**pp = %d\n", **pp);           // 100 — follow two levels

    /* Pointers and arrays */
    int nums_arr[] = {5, 10, 15, 20};      // Array of 4 ints
    int size = sizeof(nums_arr) / sizeof(nums_arr[0]);  // Calculate size
    // sizeof(nums_arr) = 16 bytes (4 ints * 4 bytes)
    // sizeof(nums_arr[0]) = 4 bytes
    // 16 / 4 = 4 elements

    print_array(nums_arr, size);           // Pass array (decays to pointer)

    /* ==========================
       SECTION 16: STRUCTS
       ========================== */

    Student s1 = { "Alice", 20, 3.8 };     // Initialize all members at once
    Student s2;                             // Declare empty struct
    s2.age = 22;                            // Set members one by one using '.'
    strcpy(s2.name, "Bob");                // Copy string into struct member
    s2.gpa = 3.5;

    printf("Name: %s, Age: %d, GPA: %.2f\n", s1.name, s1.age, s1.gpa);

    /* Struct with pointer — use '->' instead of '.' */
    Student *sp = &s1;                     // Pointer to a struct
    printf("Name via ptr: %s\n", sp->name);// -> means (*sp).name
    printf("Age via ptr: %d\n", sp->age);  // -> means (*sp).age

    /* Array of structs */
    Student class[3] = {
        { "Alice", 20, 3.8 },              // First student
        { "Bob", 22, 3.5 },                // Second student
        { "Charlie", 21, 3.9 }             // Third student
    };
    for (int i = 0; i < 3; i++) {          // Loop through all students
        printf("%s: %.2f\n", class[i].name, class[i].gpa);
    }

    /* Nested structs */
    typedef struct {
        int month;                          // Month (1-12)
        int day;                            // Day (1-31)
        int year;                           // Year
    } Date;

    typedef struct {
        char title[100];                    // Book title
        char author[50];                    // Author name
        Date published;                     // Nested struct
        int num_pages;                      // Number of pages
    } Book;

    Book book = {
        .title = "The C Programming Language",
        .author = "Kernighan & Ritchie",
        .published = { .month = 5, .day = 1, .year = 1978 },
        .num_pages = 272
    };

    printf("Title: %s\n", book.title);
    printf("Published: %d/%d/%d\n",
           book.published.month,
           book.published.day,
           book.published.year);

    /* Struct with function pointers */
    typedef struct {
        const char *name;                   // Animal name
        void (*speak)(void);                // Function pointer — "method"
    } Animal;

    void dog_speak(void) { printf("Woof!\n"); }
    void cat_speak(void) { printf("Meow!\n"); }

    Animal animals[2] = {
        { "Rex", dog_speak },              // Dog named Rex
        { "Whiskers", cat_speak }          // Cat named Whiskers
    };

    for (int i = 0; i < 2; i++) {          // Loop through animals
        printf("%s says: ", animals[i].name);
        animals[i].speak();                // Call through function pointer
    }

    /* ==========================
       SECTION 17: DYNAMIC MEMORY (malloc/free)
       ========================== */

    int n = 5;                              // How many integers we want

    /* malloc — allocate memory on the heap */
    int *dynamic_arr = (int *)malloc(n * sizeof(int));
    // malloc(n * sizeof(int)) = ask for n*4 bytes
    // Returns void* — cast to (int*)
    // Memory contains GARBAGE until you set values

    if (dynamic_arr == NULL) {              // ALWAYS check if malloc succeeded
        printf("Memory allocation failed!\n");
        return 1;                           // Exit with error code
    }

    for (int i = 0; i < n; i++) {          // Fill the array
        dynamic_arr[i] = i * 10;           // 0, 10, 20, 30, 40
    }

    for (int i = 0; i < n; i++) {          // Print the array
        printf("%d ", dynamic_arr[i]);
    }
    printf("\n");

    /* calloc — allocate AND zero everything */
    int *zeroed = (int *)calloc(5, sizeof(int));
    // All 5 integers are guaranteed to be 0
    // calloc(count, size_each)

    /* realloc — resize existing allocation */
    int *resized = (int *)realloc(dynamic_arr, 10 * sizeof(int));
    // Resize to hold 10 ints instead of 5
    // Old data preserved, new space is garbage
    // Use a temp pointer — if realloc fails, original is still valid
    if (resized == NULL) {                  // Check if resize failed
        free(dynamic_arr);                  // Free original on failure
        return 1;
    }
    dynamic_arr = resized;                  // Update pointer

    /* Dynamic struct array */
    Student *students = (Student *)malloc(3 * sizeof(Student));
    if (students == NULL) return 1;         // Check allocation

    strcpy(students[0].name, "Alice");      // Set name
    students[0].score = 95;                 // Set score

    strcpy(students[1].name, "Bob");
    students[1].score = 87;

    strcpy(students[2].name, "Charlie");
    students[2].score = 92;

    for (int i = 0; i < 3; i++) {          // Loop through array
        printf("%s: %d\n",
               students[i].name,            // Access name
               students[i].score);          // Access score
    }

    /* ALWAYS free what you allocate */
    free(dynamic_arr);                      // Return memory to the system
    dynamic_arr = NULL;                     // Prevent accidental reuse (dangling ptr)
    free(zeroed);                           // Free the calloc'd memory too
    free(students);                         // Free the struct array

    /* ==========================
       SECTION 18: FILE I/O
       ========================== */

    /* --- Writing to a file --- */
    FILE *fp = fopen("output.txt", "w");    // Open file for writing
    // "w" = write (creates new or overwrites)
    // "a" = append (adds to end of existing)
    // "r" = read

    if (fp == NULL) {                       // Check if file opened successfully
        printf("Error opening file!\n");
        return 1;
    }

    fprintf(fp, "Name: Alice\n");           // Write to file (like printf)
    fprintf(fp, "Age: %d\n", 25);           // Format specifiers work too
    fprintf(fp, "GPA: %.2f\n", 3.85);

    for (int i = 1; i <= 5; i++) {         // Write multiple lines
        fprintf(fp, "Line %d\n", i);
    }

    fclose(fp);                             // ALWAYS close the file!

    /* --- Reading from a file --- */
    FILE *fp2 = fopen("output.txt", "r");   // Open for reading

    if (fp2 == NULL) {                      // Check if file exists
        printf("File not found!\n");
        return 1;
    }

    char line[256];                         // Buffer for each line
    while (fgets(line, sizeof(line), fp2) != NULL) {
        // fgets returns NULL when end of file is reached
        printf("%s", line);                 // Print each line
        // No \n needed — fgets keeps the newline from the file
    }

    fclose(fp2);                            // Close the file

    /* ==========================
       SECTION 19: ENUMS
       ========================== */

    Day today = WEDNESDAY;                  // Use enum value
    printf("Day number: %d\n", today);      // 2

    Color c = GREEN;
    printf("Color: %d\n", c);               // 2

    /* Use enum in switch */
    switch (today) {
        case MONDAY: printf("Start of week\n"); break;
        case FRIDAY: printf("Almost weekend!\n"); break;
        case SATURDAY:
        case SUNDAY: printf("Weekend!\n"); break;
        default: printf("Midweek\n"); break;
    }

    /* ==========================
       SECTION 20: UNIONS
       ========================== */

    Data d;
    printf("sizeof(Data) = %zu\n", sizeof(Data));   // 4 (largest member)

    d.i = 65;                             // Store int 65
    printf("d.i = %d\n", d.i);            // 65
    printf("d.c = %c\n", d.c);            // 'A' (65 = ASCII 'A')
    // Same memory interpreted differently!

    d.f = 3.14f;                          // Now float overwrites the int
    printf("d.f = %f\n", d.f);            // 3.14
    // d.i is now garbage — same memory was overwritten

    /* ==========================
       SECTION 21: TYPE CASTING
       ========================== */

    int int_val = 5;                        // Integer
    float float_val = (float)int_val;       // Cast int to float → 5.0

    float pi_cast = 3.99f;                 // Float
    int truncated = (int)pi_cast;           // Cast float to int → 3 (NOT 4!)
                                            // Casting truncates, doesn't round

    char letter = 'A';                      // Character
    int ascii_val = (int)letter;            // Cast char to int → 65 (ASCII code)

    /* ==========================
       SECTION 22: MATH LIBRARY (math.h)
       ========================== */

    double num = 16.0;                      // A number
    printf("sqrt(%.1f) = %.1f\n", num, sqrt(num));  // Square root: 4.0

    double base = 2.0, exponent = 3.0;
    printf("%.1f^%.1f = %.1f\n", base, exponent, pow(base, exponent));  // 8.0

    double angle = 3.14159 / 4;             // 45 degrees in radians
    printf("sin(45°) = %.4f\n", sin(angle));  // 0.7071
    printf("cos(45°) = %.4f\n", cos(angle));  // 0.7071

    int negative = -42;
    printf("abs(%d) = %d\n", negative, abs(negative));  // 42

    double decimal = 3.7;
    printf("floor(%.1f) = %.1f\n", decimal, floor(decimal));  // 3.0
    printf("ceil(%.1f) = %.1f\n", decimal, ceil(decimal));    // 4.0
    printf("round(%.1f) = %.1f\n", decimal, round(decimal));  // 4.0

    /* ==========================
       SECTION 23: TIME LIBRARY (time.h)
       ========================== */

    time_t current_time = time(NULL);       // Get current time (seconds since epoch)
    printf("Current time: %ld\n", current_time);

    clock_t start = clock();                // Start timing
    // ... code to time ...
    for (int i = 0; i < 1000000; i++) {    // Some work
        volatile int temp = i * 2;         // volatile prevents optimization
    }
    clock_t end = clock();                  // Stop timing
    double cpu_time = ((double)(end - start)) / CLOCKS_PER_SEC;
    printf("CPU time: %f seconds\n", cpu_time);

    /* Convert time to readable format */
    struct tm *time_info = localtime(&current_time);
    printf("Year: %d\n", time_info->tm_year + 1900);  // tm_year is years since 1900
    printf("Month: %d\n", time_info->tm_mon + 1);     // tm_mon is 0-11
    printf("Day: %d\n", time_info->tm_mday);          // Day of month (1-31)

    /* ==========================
       SECTION 24: VARIABLE ARGUMENTS (stdarg.h)
       ========================== */

    /* Function that accepts variable number of arguments */
    print_numbers(3, 10, 20, 30);          // Print 3 numbers: 10, 20, 30
    print_numbers(5, 1, 2, 3, 4, 5);       // Print 5 numbers

    /* ==========================
       SECTION 25: FUNCTION POINTERS
       ========================== */

    int (*func_ptr)(int, int);              // Pointer to function(int, int) → int

    func_ptr = add;                         // Point to add function
    printf("Result: %d\n", func_ptr(3, 4)); // 7

    func_ptr = subtract;                    // Now point to subtract
    printf("Result: %d\n", func_ptr(3, 4)); // -1

    /* Pass function as argument (callback) */
    printf("Add: %d\n", calculate(5, 3, add));       // 8
    printf("Sub: %d\n", calculate(5, 3, subtract));  // 2

    /* ==========================
       SECTION 26: BITWISE OPERATORS
       ========================== */

    unsigned char bit_a = 0b00001100;       // 12 in binary: 00001100
    unsigned char bit_b = 0b00001010;       // 10 in binary: 00001010

    /* AND — both bits must be 1 */
    printf("%d\n", bit_a & bit_b);         // 00001000 = 8

    /* OR — at least one bit is 1 */
    printf("%d\n", bit_a | bit_b);         // 00001110 = 14

    /* XOR — bits are different */
    printf("%d\n", bit_a ^ bit_b);         // 00000110 = 6

    /* NOT — flip all bits */
    printf("%d\n", ~bit_a & 0xFF);         // 11110011 = 243 (masked to 8 bits)

    /* Left shift — multiply by 2^n */
    printf("%d\n", bit_a << 1);            // 00011000 = 24 (12 * 2)
    printf("%d\n", bit_a << 2);            // 00110000 = 48 (12 * 4)

    /* Right shift — divide by 2^n */
    printf("%d\n", bit_a >> 1);            // 00000110 = 6 (12 / 2)

    /* Practical: check if a bit is set */
    unsigned char flags = 0b00000101;       // Flags: bit 0 and bit 2 are on
    if (flags & (1 << 0)) {                // Check bit 0
        printf("Bit 0 is ON\n");           // Prints
    }
    if (flags & (1 << 1)) {                // Check bit 1
        printf("Bit 1 is ON\n");           // Doesn't print
    }

    /* ==========================
       SECTION 27: ASSERTIONS (assert.h)
       ========================== */

    int test_value = 42;
    assert(test_value > 0);                // Passes — test_value is positive
    // assert(test_value < 0);             // FAILS — program aborts with error message

    /* ==========================
       SECTION 28: LINKED LIST
       ========================== */

    Node *list = NULL;                      // Empty list (head is NULL)

    list = insert_front(list, 30);          // List: 30 -> NULL
    list = insert_front(list, 20);          // List: 20 -> 30 -> NULL
    list = insert_front(list, 10);          // List: 10 -> 20 -> 30 -> NULL

    print_list(list);                       // Prints: 10 -> 20 -> 30 -> NULL

    free_list(list);                        // Free all memory

    /* ==========================
       SECTION 29: COMMON ERRORS & HOW TO AVOID THEM
       ========================== */

    /* ERROR 1: Segmentation Fault */
    int *null_ptr = NULL;                  // Points to nothing
    // *null_ptr = 42;                     // 💥 CRASH — no memory there!
    // FIX: Always check for NULL before using a pointer
    if (null_ptr != NULL) {                // This prevents the crash
        *null_ptr = 42;                    // Only runs if pointer is valid
    }

    /* ERROR 2: Buffer Overflow */
    char small_buf[5];                     // Only 5 bytes
    // strcpy(small_buf, "Hello World");  // 💥 CRASH — 12 bytes into 5!
    // FIX: Use safe functions
    strncpy(small_buf, "Hello", sizeof(small_buf) - 1); // Copy safely
    small_buf[sizeof(small_buf) - 1] = '\0';             // Force terminator

    /* ERROR 3: Missing null terminator */
    char manual[4];                        // 4 bytes
    manual[0] = 'H';                       // Set each character
    manual[1] = 'i';
    manual[2] = '!';
    manual[3] = '\0';                      // MUST add terminator!
    // Without manual[3] = '\0', printf reads past the array

    /* ERROR 4: scanf missing & */
    int bad_input;
    // scanf("%d", bad_input);            // 💥 CRASH — writes to garbage address
    scanf("%d", &bad_input);              // ✅ CORRECT — & gives the address

    /* ERROR 5: String comparison with == */
    char str1[] = "Hello";                // Two separate arrays
    char str2[] = "Hello";                // Same content, different memory
    // if (str1 == str2)                  // WRONG — compares ADDRESSES, not content
    if (strcmp(str1, str2) == 0) {        // ✅ CORRECT — compares character by character
        printf("Strings are equal!\n");
    }

    /* ERROR 6: Integer division surprise */
    int div_a = 7, div_b = 2;
    printf("%d\n", div_a / div_b);        // Prints 3, NOT 3.5!
    // FIX: cast one operand to float
    printf("%.1f\n", (float)div_a / div_b);  // Prints 3.5

    /* ERROR 7: Returning pointer to local variable */
    char *good_result = good_greeting("Alice");  // Get dynamically allocated string
    if (good_result != NULL) {             // Check for NULL
        printf("%s\n", good_result);       // "Hello, Alice!"
        free(good_result);                 // MUST free it!
    }

    /* ERROR 8: Off-by-one in loops */
    int arr5[5] = {1, 2, 3, 4, 5};        // Valid indices: 0, 1, 2, 3, 4
    // for (int i = 0; i <= 5; i++)       // 💥 i=5 is OUT OF BOUNDS!
    for (int i = 0; i < 5; i++) {         // ✅ CORRECT: use < not <=
        printf("%d ", arr5[i]);
    }
    printf("\n");

    /* ==========================
       SECTION 30: GOLDEN RULES OF C
       ========================== */
    /*
     * 1. Always initialize pointers (to NULL or a valid address)
     * 2. Every malloc/calloc MUST have a matching free
     * 3. ALWAYS check if malloc returned NULL
     * 4. Every string needs a '\0' — allocate one extra byte
     * 5. Use & in scanf for non-array variables
     * 6. Use strcmp to compare strings, NEVER ==
     * 7. Never return address of a local variable
     * 8. Arrays are 0-indexed: arr[0] to arr[n-1]
     * 9. Use sizeof(buf)-1 in safe string functions
     * 10. Draw memory diagrams — if you can draw it, you understand it
     */

    return 0;                               // 0 = program succeeded
}                                           // End of main

/* ==========================
   FUNCTION DEFINITIONS
   ========================== */

/* Function that takes two ints and returns their sum */
int add(int a, int b) {                    // Receives COPIES of the arguments
    return a + b;                           // Return the sum to the caller
}

/* Function that subtracts */
int subtract(int a, int b) {               // Takes two ints
    return a - b;                           // Returns difference
}

/* Function that returns nothing (void) */
void greet(char name[]) {                  // Receives a copy of the string pointer
    printf("Hello, %s!\n", name);          // Print greeting
    // No return statement needed for void
}

/* Pass by value — changes DON'T affect the original */
void try_change(int x) {                   // x is a COPY of the original
    x = 100;                                // Only changes the local copy
}                                           // Original is untouched

/* Pass by pointer — changes AFFECT the original */
void real_change(int *p) {                 // p is a POINTER to the original
    *p = 100;                               // *p = change value at that address
}                                           // Original IS modified

/* Recursive factorial function */
int factorial(int n) {                     // Takes an integer
    if (n <= 1) {                          // Base case: stop condition
        return 1;                           // 0! = 1, 1! = 1
    }
    return n * factorial(n - 1);           // Recursive call: n * (n-1)!
}

/* Recursive fibonacci function */
int fibonacci(int n) {                     // Takes an integer
    if (n <= 0) return 0;                  // Base case 1
    if (n == 1) return 1;                  // Base case 2
    return fibonacci(n-1) + fibonacci(n-2);// Sum of two previous
}

/* Function that takes pointer to array */
void print_array(int *arr, int size) {     // Receives pointer to array
    for (int i = 0; i < size; i++) {       // Loop through elements
        printf("%d ", arr[i]);             // Print each element
        // Same as: printf("%d ", *(arr + i));
    }
    printf("\n");
}

/* Function that takes struct pointer */
void move_point(Point *p, float dx, float dy) {
    p->x = p->x + dx;                      // -> means (*p).x
    p->y = p->y + dy;                      // Modify the original struct
}

void print_point(Point *p) {
    printf("(%.1f, %.1f)\n", p->x, p->y);
}

/* Function that returns dynamically allocated string */
char* good_greeting(const char *name) {
    size_t len = strlen(name) + 20;         // Calculate needed size
    char *msg = (char *)malloc(len);        // Allocate on heap
    if (msg == NULL) return NULL;           // Check success
    snprintf(msg, len, "Hello, %s!", name); // Fill it
    return msg;                             // Heap memory survives
}                                           // Caller must free() it!

/* Function that takes function pointer */
int calculate(int x, int y, int (*operation)(int, int)) {
    // operation is a pointer to a function that takes 2 ints, returns int
    return operation(x, y);                 // Call the function through pointer
}

/* Linked list functions */
Node* insert_front(Node *head, int value) {
    Node *new_node = (Node *)malloc(sizeof(Node));  // Allocate new node
    if (new_node == NULL) return head;              // Check success
    new_node->data = value;                         // Set the data
    new_node->next = head;                          // Point to old head
    return new_node;                                // New node becomes the head
}

void print_list(Node *head) {
    Node *current = head;                   // Start at head
    while (current != NULL) {               // Until we reach the end
        printf("%d -> ", current->data);    // Print data
        current = current->next;            // Move to next node
    }
    printf("NULL\n");                       // End of list
}

void free_list(Node *head) {
    Node *current = head;                   // Start at head
    while (current != NULL) {               // While there are nodes
        Node *temp = current;               // Save current node
        current = current->next;            // Move to next FIRST
        free(temp);                         // Now free the saved node
    }
}

/* Variable arguments function */
void print_numbers(int count, ...) {        // ... means variable arguments
    va_list args;                           // Declare argument list
    va_start(args, count);                  // Initialize to start after 'count'

    for (int i = 0; i < count; i++) {       // Loop count times
        int num = va_arg(args, int);        // Get next int argument
        printf("%d ", num);                 // Print it
    }
    printf("\n");

    va_end(args);                           // Clean up
}

/* ==========================
   END OF COMPLETE GUIDE
   ========================== */
