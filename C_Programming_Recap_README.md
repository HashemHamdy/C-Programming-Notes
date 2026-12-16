# C Programming — Illustrated Recap & Practical Guide

**A focused, example-driven C reference for students and self-learners.**

![C](https://img.shields.io/badge/Language-C-00599C?style=for-the-badge&logo=c&logoColor=white) ![C11](https://img.shields.io/badge/Examples-C11-334155?style=for-the-badge) ![Level](https://img.shields.io/badge/Level-Beginner_to_Intermediate-16A34A?style=for-the-badge)

> [!NOTE]
> This guide is adapted and edited from the supplied C recap. It prioritizes practical understanding, safe code patterns, and explanations of common mistakes. It is a **recap of selected topics**, not a complete reference to every part of C.

## Contents

- [Getting started](#getting-started)
- [Input and output](#inputoutput-with-printf-and-scanf)
- [Dynamic memory](#memory-management-with-malloc-calloc-realloc-and-free)
- [Structures](#structs)
- [Pointers](#pointer-basics)
- [Common C mistakes](#common-beginner-errors-in-c)
- [Quick reference](#quick-reference-cheat-sheet)
- [Five rules to remember](#five-rules-to-remember)
- [Further reading](#further-reading)

## Getting started

Save any self-contained example as `example.c` and compile it with a C11 compiler:

```bash
gcc -std=c11 -Wall -Wextra -Wpedantic -o example example.c
./example
```

For debugging memory errors where supported by your compiler and platform:

```bash
gcc -std=c11 -g -O1 -fsanitize=address,undefined -fno-omit-frame-pointer -o example example.c
./example
```

> [!TIP]
> Code blocks containing only `printf` statements illustrate formatting and are intended to be placed inside a function. Never execute the intentionally incorrect lines shown in comments.

---

*A structured reference covering the core concepts of C for peer tutoring.*

---

## Input/Output with printf and scanf

C uses **format-string-based** I/O from `<stdio.h>`. You must provide format specifiers that match your data types exactly.

```c
#include <stdio.h>

int main(void) {
    int age = 25;
    float gpa = 3.8;
    char name[50];

    // === OUTPUT with printf ===
    printf("Name: %s\n", "Alice");
    printf("Age: %d\n", age);
    printf("GPA: %.2f\n", gpa);
    printf("Combined: %s is %d years old with GPA %.2f\n", "Alice", age, gpa);

    // === INPUT with scanf ===
    printf("Enter your name: ");
    scanf("%49s", name);       // width limit prevents overflow

    printf("Enter your age: ");
    scanf("%d", &age);         // & passes the address of age

    printf("Enter your GPA: ");
    scanf("%f", &gpa);

    printf("Hello %s! Age: %d, GPA: %.2f\n", name, age, gpa);

    return 0;
}
```

> [!IMPORTANT]
> In `printf`, a `float` argument is promoted to `double` and printed with `%f`. In `scanf`, `%f` expects `float *`, while `%lf` expects `double *`. Always check `scanf`'s return value before using input.

### Format Specifiers to Memorize

| Specifier | Type | Example |
| --- | --- | --- |
| `%d` | `int` | `printf("%d", 42)` |
| `%f` | `float` / `double` | `printf("%f", 3.14)` |
| `%lf` | `double` (in scanf) | `scanf("%lf", &d)` |
| `%c` | `char` | `printf("%c", 'A')` |
| `%s` | `char*` (string) | `printf("%s", "hello")` |
| `%p` | pointer address | `printf("%p", (void*)ptr)` |
| `%ld` | `long` | `printf("%ld", 100000L)` |
| `%x` | hex integer | `printf("%x", 255)` → `ff` |
| `%o` | octal integer | `printf("%o", 8)` → `10` |
| `%u` | `unsigned int` | `printf("%u", 42u)` |
| `%zu` | `size_t` | `printf("%zu", sizeof(int))` |
| `%%` | literal `%` | `printf("100%%")` |

### Format Modifiers

```c
printf("%10d\n", 42);      // right-align in 10-char field: "        42"
printf("%-10d|\n", 42);    // left-align:  "42        |"
printf("%05d\n", 42);      // zero-padded: "00042"
printf("%.3f\n", 3.14159); // 3 decimal places: "3.142"
printf("%10.2f\n", 3.14);  // 10-wide, 2 decimals: "      3.14"
```

### Reading Full Lines (with spaces)

```c
#include <stdio.h>

int main(void) {
    char sentence[100];

    // scanf("%s") stops at whitespace — NOT for full lines
    // Use fgets instead:
    printf("Enter a sentence: ");
    fgets(sentence, sizeof(sentence), stdin);

    // fgets includes the newline — remove it if needed:
    // Find and replace '\n' with '\0'
    for (int i = 0; sentence[i] != '\0'; i++) {
        if (sentence[i] == '\n') {
            sentence[i] = '\0';
            break;
        }
    }

    printf("You said: %s\n", sentence);
    return 0;
}
```

---

## Memory Management with malloc, calloc, realloc, and free

C gives you **direct control** over memory. There are no automatic constructors, destructors, or garbage collection.

### malloc — Allocate Uninitialized Memory

```c
#include <stdio.h>
#include <stdlib.h>

int main(void) {
    // Allocate space for 5 integers
    int *arr = malloc(5 * sizeof(int));

    // ALWAYS check if malloc succeeded
    if (arr == NULL) {
        fprintf(stderr, "Memory allocation failed!\n");
        return 1;
    }

    // Use the memory
    for (int i = 0; i < 5; i++) {
        arr[i] = i * 10;    // Newly allocated elements have indeterminate values until set
    }

    // Print to verify
    for (int i = 0; i < 5; i++) {
        printf("arr[%d] = %d\n", i, arr[i]);
    }

    // Free allocated memory when no longer needed
    free(arr);
    arr = NULL;   // Prevent dangling pointer (optional but good practice)

    return 0;
}
```

### calloc — Allocate Zero-Initialized Memory

```c
#include <stdio.h>
#include <stdlib.h>

int main(void) {
    // calloc(count, size) — allocates and zero-initializes the bytes
    int *arr = calloc(5, sizeof(int));

    if (arr == NULL) {
        fprintf(stderr, "Allocation failed!\n");
        return 1;
    }

    // All integer elements are initialized to 0
    for (int i = 0; i < 5; i++) {
        printf("arr[%d] = %d\n", i, arr[i]);  // All print 0
    }

    free(arr);
    return 0;
}
```

### realloc — Resize Previously Allocated Memory

```c
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

int main(void) {
    // Start with space for 3 integers
    int *arr = malloc(3 * sizeof(int));
    if (arr == NULL) return 1;

    arr[0] = 10;
    arr[1] = 20;
    arr[2] = 30;

    // Need more space — resize to 6 integers
    int *temp = realloc(arr, 6 * sizeof(int));
    if (temp == NULL) {
        // realloc failed — original arr is still valid!
        free(arr);
        return 1;
    }
    arr = temp;  // Update pointer (realloc may have moved the block)

    // Old data is preserved, new space is uninitialized
    arr[3] = 40;
    arr[4] = 50;
    arr[5] = 60;

    for (int i = 0; i < 6; i++) {
        printf("arr[%d] = %d\n", i, arr[i]);
    }

    free(arr);
    return 0;
}
```

### Dynamic String Example

```c
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

int main(void) {
    // Build a string dynamically
    char *greeting = malloc(1 * sizeof(char));
    if (greeting == NULL) return 1;
    greeting[0] = '\0';  // Start with empty string

    const char *words[] = {"Hello", " ", "World", "!"};
    int num_words = 4;

    for (int i = 0; i < num_words; i++) {
        size_t old_len = strlen(greeting);
        size_t add_len = strlen(words[i]);

        // Resize to fit old + new + null terminator
        char *temp = realloc(greeting, old_len + add_len + 1);
        if (temp == NULL) {
            free(greeting);
            return 1;
        }
        greeting = temp;

        // Append the new word
        strcpy(greeting + old_len, words[i]);
    }

    printf("%s\n", greeting);  // "Hello World!"

    free(greeting);
    return 0;
}
```

> [!NOTE]
> In C, the result of `malloc` does not need an explicit cast. For `realloc`, a failed nonzero-size request leaves the original allocation valid.

### Memory Management Rules

```text
1. Allocate only what you need, and release each allocation once.
2. Check malloc/calloc/realloc for NULL before using the result.
3. Never access freed memory or free a pointer twice.
4. Use a temporary pointer when growing a block with realloc.
5. Setting a freed pointer to NULL helps only that pointer, not its aliases.
```

---

## Structs

Structs group **related data** together. In C, structs hold data only — functions that operate on them are written separately.

### Basic Struct

```c
#include <stdio.h>

// Define a struct
struct Point {
    float x;
    float y;
};

int main(void) {
    // Declare and initialize
    struct Point p1;
    p1.x = 3.0;
    p1.y = 4.0;

    // Declare and initialize at once (C99 designated initializers)
    struct Point p2 = { .x = 1.0, .y = 2.0 };

    // Or positional initialization
    struct Point p3 = { 5.0, 6.0 };

    printf("p1: (%.1f, %.1f)\n", p1.x, p1.y);
    printf("p2: (%.1f, %.1f)\n", p2.x, p2.y);
    printf("p3: (%.1f, %.1f)\n", p3.x, p3.y);

    return 0;
}
```

### typedef — Avoid Writing struct Every Time

```c
#include <stdio.h>

// typedef gives the struct a shorter name
typedef struct {
    char name[50];
    int id;
    float gpa;
} Student;

// Functions that operate on structs
void print_student(Student s) {
    printf("ID: %d | Name: %s | GPA: %.2f\n", s.id, s.name, s.gpa);
}

// Pass by pointer to avoid copying large structs
void update_gpa(Student *s, float new_gpa) {
    s->gpa = new_gpa;   // -> is shorthand for (*s).gpa
}

int main(void) {
    Student alice = { .name = "Alice", .id = 101, .gpa = 3.5 };
    Student bob = { .name = "Bob", .id = 102, .gpa = 3.8 };

    print_student(alice);
    print_student(bob);

    update_gpa(&alice, 3.9);    // Pass address
    print_student(alice);       // GPA is now 3.9

    return 0;
}
```

### Structs with Arrays and Nested Structs

```c
#include <stdio.h>

typedef struct {
    int month;
    int day;
    int year;
} Date;

typedef struct {
    char title[100];
    char author[50];
    Date published;      // Nested struct
    int num_pages;
} Book;

int main(void) {
    Book book = {
        .title = "The C Programming Language",
        .author = "Kernighan & Ritchie",
        .published = { .month = 5, .day = 1, .year = 1978 },
        .num_pages = 272
    };

    printf("Title: %s\n", book.title);
    printf("Author: %s\n", book.author);
    printf("Published: %d/%d/%d\n",
           book.published.month,
           book.published.day,
           book.published.year);
    printf("Pages: %d\n", book.num_pages);

    return 0;
}
```

### Array of Structs

```c
#include <stdio.h>

typedef struct {
    char name[30];
    int score;
} Player;

int main(void) {
    Player team[3] = {
        { "Alice", 95 },
        { "Bob", 87 },
        { "Charlie", 92 }
    };

    // Find highest score
    int best = 0;
    for (int i = 1; i < 3; i++) {
        if (team[i].score > team[best].score) {
            best = i;
        }
    }

    printf("Top player: %s with %d points\n", team[best].name, team[best].score);

    return 0;
}
```

### Struct with Function Pointers (Simulating Methods)

```c
#include <stdio.h>

typedef struct {
    const char *name;
    void (*speak)(void);   // Function pointer — C's version of a "method"
} Animal;

void dog_speak(void) { printf("Woof!\n"); }
void cat_speak(void) { printf("Meow!\n"); }
void bird_speak(void) { printf("Tweet!\n"); }

int main(void) {
    Animal animals[3] = {
        { "Rex",      dog_speak  },
        { "Whiskers", cat_speak  },
        { "Tweety",   bird_speak }
    };

    for (int i = 0; i < 3; i++) {
        printf("%s says: ", animals[i].name);
        animals[i].speak();    // Call through function pointer
    }

    return 0;
}
```

---

## Pointer Basics

Pointers are variables that **store memory addresses**. They enable indirect access to objects and are central to many C interfaces.

### The Fundamentals

```c
#include <stdio.h>

int main(void) {
    int x = 42;
    int *p = &x;     // p stores the address of x

    printf("Value of x:    %d\n", x);       // 42
    printf("Address of x:  %p\n", (void*)&x); // e.g., 0x7ffd5e8a
    printf("Value of p:    %p\n", (void*)p);  // same as above
    printf("*p (deref):    %d\n", *p);       // 42 — follow the pointer

    // Modify x through the pointer
    *p = 100;
    printf("x is now:      %d\n", x);       // 100

    return 0;
}
```

### Key Operators

```c
int x = 10;
int *p = &x;   // & obtains the address
*p = 20;       // * accesses the pointed-to value
int y = *p;    // y == 20
```

### Pointer Arithmetic

```c
#include <stdio.h>

int main(void) {
    int arr[] = {10, 20, 30, 40, 50};
    int *p = arr;       // Same as: p = &arr[0]

    printf("*p     = %d\n", *p);        // 10 (arr[0])
    printf("*(p+1) = %d\n", *(p + 1));  // 20 (arr[1])
    printf("*(p+2) = %d\n", *(p + 2));  // 30 (arr[2])

    // p+1 moves by sizeof(int) bytes, not just 1 byte
    printf("p      = %p\n", (void*)p);
    printf("p+1    = %p\n", (void*)(p + 1));  // 4 bytes later (on most systems)

    // Move the pointer itself
    p++;              // Now points to arr[1]
    printf("*p = %d\n", *p);   // 20

    p += 2;           // Now points to arr[3]
    printf("*p = %d\n", *p);   // 40

    // Pointer subtraction = number of elements between
    int *q = &arr[4];
    printf("Distance: %ld elements\n", (long)(q - p));  // 1

    return 0;
}
```

> [!TIP]
> An array is not a pointer. In most expressions, an array expression converts to a pointer to its first element, but `sizeof array` and `&array` behave differently.

### Pointers and Arrays — Related, but Not Identical

```c
#include <stdio.h>

int main(void) {
    int arr[] = {10, 20, 30, 40, 50};

    // These are equivalent:
    printf("arr[2]  = %d\n", arr[2]);       // 30
    printf("*(arr+2) = %d\n", *(arr + 2));  // 30

    // Array name "decays" to a pointer in most expressions
    int *p = arr;     // p points to arr[0]

    // Traverse with a pointer
    for (int *p = arr; p < arr + 5; p++) {
        printf("%d ", *p);   // 10 20 30 40 50
    }
    printf("\n");

    return 0;
}
```

### Pointers and Functions (Simulating Pass-by-Reference)

```c
#include <stdio.h>

// C has no pass-by-reference. Use pointers instead:

void swap(int *a, int *b) {
    int temp = *a;
    *a = *b;
    *b = temp;
}

void get_min_max(int arr[], int size, int *min, int *max) {
    *min = arr[0];
    *max = arr[0];
    for (int i = 1; i < size; i++) {
        if (arr[i] < *min) *min = arr[i];
        if (arr[i] > *max) *max = arr[i];
    }
}

int main(void) {
    // Swap example
    int x = 10, y = 20;
    printf("Before: x=%d, y=%d\n", x, y);
    swap(&x, &y);
    printf("After:  x=%d, y=%d\n", x, y);

    // Return multiple values through pointers
    int data[] = {5, 2, 9, 1, 7};
    int minimum, maximum;
    get_min_max(data, 5, &minimum, &maximum);
    printf("Min: %d, Max: %d\n", minimum, maximum);

    return 0;
}
```

### const with Pointers

```c
#include <stdio.h>

int main(void) {
    int x = 10;
    int y = 20;

    // Read declarations RIGHT to LEFT:

    // "p1 is a pointer to a const int"
    const int *p1 = &x;
    // *p1 = 30;     // ❌ ERROR: cannot change the VALUE
    p1 = &y;         // ✅ OK: can change the POINTER

    // "p2 is a const pointer to an int"
    int *const p2 = &x;
    *p2 = 30;        // ✅ OK: can change the VALUE
    // p2 = &y;      // ❌ ERROR: cannot change the POINTER

    // "p3 is a const pointer to a const int"
    const int *const p3 = &x;
    // *p3 = 30;     // ❌ ERROR
    // p3 = &y;      // ❌ ERROR

    printf("x = %d\n", x);
    return 0;
}
```

### Pointers to Pointers (Double Pointers)

```c
#include <stdio.h>
#include <stdlib.h>

// Double pointers are needed when a function must modify a pointer itself
void allocate_array(int **ptr, int size) {
    *ptr = malloc(size * sizeof(int));
    if (*ptr != NULL) {
        for (int i = 0; i < size; i++) {
            (*ptr)[i] = i * 10;
        }
    }
}

int main(void) {
    int *arr = NULL;

    allocate_array(&arr, 5);   // Pass address of the pointer

    if (arr != NULL) {
        for (int i = 0; i < 5; i++) {
            printf("arr[%d] = %d\n", i, arr[i]);
        }
        free(arr);
    }

    return 0;
}
```

---

## Common Beginner Errors in C

> [!WARNING]
> The code labeled incorrect is **illustrative and should not be executed**. Undefined behavior might crash, appear to work, or corrupt memory.

### Error 1: Segmentation Fault (Segfault)

Invalid memory access causes undefined behavior; a segmentation fault is one possible outcome, not a guarantee.

```c
#include <stdio.h>
#include <stdlib.h>

int main(void) {
    // ❌ Mistake 1: Dereferencing NULL
    int *p = NULL;
    // *p = 42;           // 💥 SEGFAULT

    // ❌ Mistake 2: Using uninitialized pointer
    int *q;               // Points to random garbage address
    // *q = 42;           // 💥 SEGFAULT (probably)

    // ❌ Mistake 3: Using memory after free (dangling pointer)
    int *r = malloc(sizeof(int));
    *r = 42;
    free(r);
    // *r = 99;           // 💥 SEGFAULT or silent corruption

    // ✅ Fix: Always initialize, check, and nullify
    int *safe = NULL;
    safe = malloc(sizeof(int));
    if (safe != NULL) {
        *safe = 42;
        printf("Value: %d\n", *safe);
        free(safe);
        safe = NULL;      // Prevent accidental reuse
    }

    return 0;
}
```

### Error 2: Buffer Overflow

Writing past the end of an array — the most dangerous and common C bug.

```c
#include <stdio.h>
#include <string.h>

int main(void) {
    char buf[5];

    // ❌ DANGEROUS: strcpy doesn't check bounds
    // strcpy(buf, "Hello, World!");  // 💥 Writes 14 bytes into 5-byte buffer

    // ❌ DANGEROUS: scanf without width limit
    // scanf("%s", buf);  // 💥 User types more than 4 chars = overflow

    // ✅ BOUNDED: strncpy requires care; always force termination
    strncpy(buf, "Hello", sizeof(buf) - 1);
    buf[sizeof(buf) - 1] = '\0';   // Ensure null termination!
    printf("buf: %s\n", buf);      // "Hell" (truncated safely)

    // ✅ SAFE: Limit scanf width
    char name[20];
    scanf("%19s", name);  // Reads at most 19 chars + '\0'

    // ✅ SAFE: Use snprintf for formatted strings
    char message[30];
    snprintf(message, sizeof(message), "Hello %s, you are %d", "Alice", 25);
    printf("%s\n", message);

    return 0;
}
```

### Error 3: Missing Null Terminator

Strings in C are arrays of characters ending with `'\0'`. Forgetting it causes chaos.

```c
#include <stdio.h>
#include <string.h>

int main(void) {
    // ❌ Forgetting the null terminator
    char str[3];
    str[0] = 'H';
    str[1] = 'i';
    str[2] = '!';
    // No str[3] = '\0'!
    // printf("%s", str);  // 💥 Reads past the array looking for '\0'

    // ✅ Always account for '\0' in your size
    char str2[4] = {'H', 'i', '!', '\0'};  // Exactly fits
    printf("%s\n", str2);  // "Hi!"

    // ✅ Or let the compiler count for you
    char str3[] = "Hi!";   // Automatically 4 bytes: 'H','i','!','\0'
    printf("Length: %zu\n", strlen(str3));  // 3 (doesn't count '\0')

    // ✅ When building strings manually, always add '\0'
    char buffer[20];
    int pos = 0;
    buffer[pos++] = 'A';
    buffer[pos++] = 'B';
    buffer[pos] = '\0';   // Don't forget!
    printf("%s\n", buffer);  // "AB"

    return 0;
}
```

### Error 4: Forgetting & in scanf

```c
#include <stdio.h>

int main(void) {
    int x;

    // ❌ WRONG: passes the VALUE of x (garbage) as an address
    // scanf("%d", x);   // 💥 Writes 42 to memory address 0x0000002A or similar

    // ✅ CORRECT: pass the ADDRESS of x
    scanf("%d", &x);

    // Arrays usually decay to pointers to their first element
    char name[50];
    scanf("%49s", name);   // ✅ Correct — no & needed

    // Note: floats need %f in scanf (not %lf — that's for double)
    float f;
    scanf("%f", &f);       // ✅ Correct

    double d;
    scanf("%lf", &d);      // ✅ %lf for double in scanf

    return 0;
}
```

### Error 5: Returning a Pointer to a Local Variable

```c
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// ❌ DANGEROUS: returns pointer to stack memory that gets destroyed
// char* bad_greeting(void) {
//     char msg[50];
//     strcpy(msg, "Hello!");
//     return msg;    // 💥 msg is destroyed when function returns!
// }

// ✅ CORRECT: allocate on the heap
char* good_greeting(const char *name) {
    // Calculate needed size: "Hello, " + name + "!" + '\0'
    size_t len = strlen("Hello, ") + strlen(name) + strlen("!") + 1;
    char *msg = malloc(len);
    if (msg == NULL) return NULL;

    snprintf(msg, len, "Hello, %s!", name);
    return msg;   // ✅ Heap memory persists after function returns
}

int main(void) {
    char *greeting = good_greeting("Alice");
    if (greeting != NULL) {
        printf("%s\n", greeting);   // "Hello, Alice!"
        free(greeting);             // Caller must free!
    }
    return 0;
}
```

### Error 6: Off-by-One Errors

```c
#include <stdio.h>

int main(void) {
    int arr[5] = {10, 20, 30, 40, 50};

    // ❌ Loop goes one past the end
    // for (int i = 0; i <= 5; i++) {   // 💥 arr[5] is out of bounds!
    //     printf("%d\n", arr[i]);
    // }

    // ✅ Correct: use < not <=
    for (int i = 0; i < 5; i++) {
        printf("arr[%d] = %d\n", i, arr[i]);
    }

    // ❌ Wrong size for string buffer
    // char buf[5] = "Hello";  // Missing room for the terminator; not a valid C string

    // ✅ Correct size
    char buf[6] = "Hello";   // 5 chars + '\0' = 6 bytes
    printf("%s\n", buf);

    return 0;
}
```

### Error 7: Using == to Compare Strings

```c
#include <stdio.h>
#include <string.h>

int main(void) {
    char name1[] = "Alice";
    char name2[] = "Alice";

    // Comparing arrays with == compares their addresses after decay.
    // if (name1 == name2) { ... } // NOT a content comparison

    if (strcmp(name1, name2) == 0) {
        puts("Strings are equal!");
    }
    return 0;
}
```

---

## Quick-Reference Cheat Sheet

| Area | Essential reference |
|---|---|
| I/O | `stdio.h`: `printf`, `scanf`, `fgets` |
| Allocation | `stdlib.h`: `malloc`, `calloc`, `realloc`, `free` |
| Strings | `string.h`: `strlen`, `strcmp`, `strcpy` |
| Character tests | `ctype.h`: `isalpha`, `isdigit`, `toupper` |
| Pointers | `&x` takes address; `*p` dereferences |
| String input | `fgets(buf, sizeof buf, stdin)` |
| String formatting | `snprintf(buf, sizeof buf, ...)` |

---

## Five Rules to Remember

1. **Initialize pointers** to a valid address or `NULL` before using them.
2. **Manage allocation ownership:** check for failure and release each owned allocation exactly once when finished.
3. **Reserve space for `\0`** at the end of every C string.
4. **Pass addresses to `scanf`** for scalar variables and check the conversion count; array arguments normally decay to pointers.
5. **Draw a memory diagram** when tracing pointer operations, array indexing, and object lifetimes.

## Further reading

The following authoritative references are useful for verifying syntax and behavior:

- [ISO/IEC 9899:2011 — C language standard (ISO catalog)](https://www.iso.org/standard/57853.html)
- [C language reference — cppreference](https://en.cppreference.com/w/c/language)
- [C input/output — cppreference](https://en.cppreference.com/w/c/io)
- [C dynamic memory management — cppreference](https://en.cppreference.com/w/c/memory)
- [SEI CERT C Coding Standard](https://wiki.sei.cmu.edu/confluence/display/c/SEI+CERT+C+Coding+Standard)

---

*Read the code · Understand the memory model · Practice with compiler warnings enabled.*
