# LemonenLang Programming Language — Basic Documentation

**Language version:** 0.5

> This documentation describes the basic features of LemonenLang. Libraries
> and their usage will be covered separately.

---

## 1. Basic Syntax Rules

The LemonenLang interpreter uses a C-like syntax.

### 1.1. Conditions and Code Blocks

Consider a simple condition:

```lmn
x = 5; // Create a variable that stores the number 5

if(x > 4) {
    lmuck("Hello,world!") // Output function
}
```

Conditions are written inside parentheses, while curly braces define a
code block — a section in which commands are executed.

### 1.2. Statement Separators

The `;` symbol is used to separate statements. This allows multiple
instructions to be written on a single line:

```lmn
y = "Hello"; lmuck(y); y = null
```

This code creates a variable, prints its value, and then assigns `null`
to it.

A semicolon at the end of the code is optional. It can also be omitted
inside curly braces.

---

## 2. Basic Language Structure

### 2.1. Dynamic Typing

LemonenLang uses dynamic typing. This means that you do not need to
explicitly specify a variable's data type when creating it.

In statically typed languages such as C++, a variable's type must be
declared explicitly:

```cpp
#include <iostream>

int main() {
    int x = 5; // Declare the data type
    std::cout << x << std::endl;
    return 0;
}
```

The equivalent example in LemonenLang is simpler:

```lmn
func main() {
    x = 5;
    lmuck(x)
}
```

The main advantage of dynamic typing is the simplicity of creating and
using variables: the programmer does not have to manually specify the
type of every variable.

### 2.2. Creating Variables

To create a variable, simply write its name and assign a value to it:

```lmn
x = 5
```

Multiple assignment is also supported:

```lmn
x,y = 5    // Both variables will receive the value 5
x,y = 5,6  // x = 5, y = 6
```

### 2.3. Data Types

LemonenLang uses the following basic data types:

| Type | Description | Example |
|---|---|---|
| `NUM` | Numeric value: integer, decimal, or hexadecimal number | `5`, `5.5`, `0x5` |
| `STR` | String | `'Hello'`, `"Hello"` |
| `BOOL` | Boolean value: true or false | `true`, `false` |
| `NULL` | Empty value | `null` |
| `ARR` | Array of values | `[5, "Hello", true, null]` |
| `DICT` | Dictionary | `{"Age": 5}` |
| `ERR` | Type representing an error | — |

### 2.4. Flow Control

**`return`** — returns a value from a function:

```lmn
func x() {
    return 5
}
```

**`break`** — exits a loop. LemonenLang also allows it to be used inside
functions. If the function is not inside a loop, executing `break`
inside it has no effect.

```lmn
while(true) {
    break
}
```

**`continue`** — skips the remaining code in the current loop iteration
and moves to the next iteration:

```lmn
while(true) {
    if(5 > 2) {
        continue
    }
}
```

### 2.5. Compound Assignment Operators

LemonenLang provides operators that shorten arithmetic assignments:

| Operator | Equivalent |
|---|---|
| `a += b` | `a = a + b` |
| `a -= b` | `a = a - b` |
| `a /= b` | `a = a / b` |
| `a *= b` | `a = a * b` |
| `a %= b` | `a = a % b` |

Increment and decrement operators are also available:

| Syntax | Equivalent |
|---|---|
| `--a` or `a--` | `a = a - 1` |
| `++a` or `a++` | `a = a + 1` |

### 2.6. Comparison and Logical Operators

Comparison operators are used to compare values:

| Operator | Meaning |
|---|---|
| `==` | Equal to |
| `<` | Less than |
| `>` | Greater than |
| `<=` | Less than or equal to |
| `>=` | Greater than or equal to |

Example:

```lmn
x = 5;

if(x > 4) {
    // Execute code if the condition is true.
}
```

Logical operators:

| Operator | Meaning |
|---|---|
| `||` | OR |
| `&&` | AND |

These are the basic operators needed to structure algorithms in
LemonenLang. Next, we will look at the built-in functions.

---

## 3. Basic LemonenLang Functions

### 3.1. Output — `lmuck()`

The `lmuck()` function outputs data. Its special feature is that it can
combine values of different types using commas, without requiring them
to be converted to a single type first.

Examples:

```lmn
// Example 1
x = 5;
lmuck(x) // Outputs the number 5

// Example 2
lmuck(5,5) // Combines the values into the string "55"

// Example 3
lmuck("Hello," + " friend")
```

### 3.2. Input — `lmout()`

The `lmout()` function receives input from the user.

```lmn
// Input without a prompt
inpl = lmout()

// Input with a text prompt
inpl = lmout("Input: ")
```

### 3.3. Type Conversion

**`lmtos()`** — converts a value to a string:

```lmn
x = 5;
lmtos(x) // Returns the string "5"
```

**`lmtod()`** — converts a value to a number:

```lmn
x = "5";
lmtod(x) // Returns the number 5
```

**`lmtype()`** — returns the data type of a value:

```lmn
x,y = 5,"Hello";

lmtype(x) // NUM
lmtype(y) // STR
```

### 3.4. Length and Array Operations

**`lmlen()`** — returns the length of a string, dictionary, or array:

```lmn
str = "Hello";
lmlen(str) // 5
```

In this example, the string contains 5 characters.

**`lmpush()`** — adds a value to the end of an array:

```lmn
arr = [];
arr.lmpush(5) // Adds the number 5 to the end of the array
```

**`lmpop()`** — removes the last element from an array:

```lmn
arr = [1,2];
arr.lmpop() // The array will contain only the number 1
```

### 3.5. Code Execution — `lemonen()`

The `lemonen()` function executes an instruction supported by the
LemonenLang interpreter.

The function has two modes:

- **`safe`** — if an error occurs, the function returns the error without
  stopping the execution of the remaining code.
- **`classic`** — an error stops the execution of all remaining
  instructions. An error is returned as a value of type `ERR`, rather
  than as a string.

Examples:

```lmn
getcode = lemonen("lmuck(5)",safe);
lmuck(getcode)

// An intentional syntax error:
lemonen("lmuck(")
```

It is not necessary to specify the second argument for `classic` mode:
it is used by default.

### 3.6. Importing Libraries and Files — `lmport`

`lmport()` or the `lmport "..."` form allows you to import available
LemonenLang libraries as well as user files.

```lmn
lmport(math)       // Import the math library
lmport "file.txt"  // Import a file from disk
```

Libraries and their usage will be covered in a separate document.

### 3.7. Value Checks

**`lmpty@`** — checks whether an array or dictionary is empty:

```lmn
dict = {};
dict.lmpty@ // true
```

The `isstr@`, `isnum@`, and `isspace@` properties provide additional
checks:

- `isstr@` — checks for a string value;
- `isnum@` — checks whether a value contains a number;
- `isspace@` — checks for whitespace characters, line breaks, and
  similar characters.

Example:

```lmn
x = "54321";
x.isnum@ // true, because the string contains a number
```

We have now covered the basic built-in functions. Next, let's look at
conditions, loops, and user-defined functions.

---

## 4. Conditions, Loops, and Functions

LemonenLang uses a C-like syntax, so the structure of its algorithms is
similar to that of many other programming languages.

### 4.1. Conditions: `if`, `else if`, and `else`

The `if` statement is used to check a condition.

```lmn
x,y = 5;

if(x == y) {
    lmuck(5)
}
```

The condition checks whether `x` and `y` are equal. If the expression is
true, the code inside the block is executed.

Conditions can also check data types:

```lmn
if(lmtype(5) == "STR") {
    lmuck("True")
}
```

In this example, the condition is false because the number `5` has the
`NUM` type, not `STR`.

More complex algorithms can also be created:

```lmn
inpl = lmtod(lmout("Enter the password: "));

if(inpl == 1010) {
    lmuck("You guessed it!")
}
```

If you need to handle other cases, use `else if` and `else`:

```lmn
inpl = lmtod(lmout("Enter your age: "));

if(inpl >= 18) {
    lmuck("You are an adult")
}
else if(inpl == 17) {
    lmuck("You have one year left until adulthood")
}
else {
    lmuck("You are not an adult")
}
```

### 4.2. The `while` Loop

The `while` loop repeats a code block as long as its condition remains
true.

For example, an infinite loop:

```lmn
while(true) {
    lmuck("Hello,world!")
}
```

This code will print `Hello,world!` endlessly.

Loops are useful for automating repetitive actions. For example, the
multiplication table for the number 2 can be printed like this:

```lmn
i = 1; // Counter variable

while(i != 10) {
    lmuck(2 * i)
    i++ // Increase the counter by one
}
```

### 4.3. The `for` Loop

The `for` loop takes three parts:

1. Creating or initializing the counter.
2. The condition for continuing the loop.
3. An expression executed at the third stage of each iteration.

The third part of `for` in LemonenLang can be any expression or
instruction. For example:

```lmn
for(i = 0;i < 10; i++) {
    lmuck(i)
}
```

This code prints the counter values from `0` to `9`.

However, the third part can also be used in an unusual way:

```lmn
for(i = 0;i < 2; lemonen("getcode = lemonen(\"lmuck(\",safe); lmuck(getcode)",safe)) {
    i++
}
```

Let's break down what happens:

1. The counter `i` is created.
2. The condition `i < 2` is checked.
3. The expression in the third part is executed — a call to `lemonen()`.
4. Inside it, the variable `getcode` is created and assigned the result
   of `lemonen("lmuck(",safe)`.
5. The value of `getcode` is then printed using `lmuck()`.

As a result, the code prints an error about an unclosed parenthesis
twice.

This feature provides more freedom when building algorithms and
controlling code execution.

### 4.4. The `fastgo` Loop

LemonenLang also has an unusual loop called `fastgo`. It repeatedly
executes a block of code that has already been prepared.

```lmn
fastgo({},1000000) // One million iterations with an empty block
```

The first argument (`{}`) contains the block of commands, while the
second argument specifies the number of iterations.

Example: iterating through an array:

```lmn
arr = [1,2,3,4,5];
i = 0;

fastgo({
    lmuck(arr[i])
    i++
}, lmlen(arr))
```

This code prints all elements of the array: `1, 2, 3, 4, 5`.

If a program does not require high performance, there is no need to
optimize every operation down to milliseconds. The convenience and
readability of the code are important too.

### 4.5. Functions

A **function** is a section of a program that performs specific actions
when called.

The main advantage of functions is that they allow code to be reused
and reduce the number of repeated instructions.

Example:

```lmn
func allvalues(arr) {
    allt = []

    if(lmtype(arr) == "ARR") {
        for(i=0;i<lmlen(arr);i++) {
            allt.lmpush(lmtype(arr[i]))
        }
        return allt
    } else {
        return null
    }
}
```

The `allvalues()` function checks whether the argument passed to it is
an array. If it is, the function iterates through its elements and
stores the type of each element in a new array.

```lmn
arr1 = [1,[],{},null];
arr2 = ["",[],5];

allvalues(arr1) // [NUM, ARR, DICT, NULL]
```

A function argument does not have to be a variable or a ready-made
value. It can also be the result of another expression or function call:

```lmn
func x(d) return d

x(lmuck("Hello,world!"))
```

In this example, the result of `lmuck("Hello,world!")` is passed as an
argument to the `x()` function.

---

## 5. Conclusion

That is all! This documentation has covered the basic features of the
LemonenLang v0.5 standard.

Libraries and the features of `lmport()` have not been covered in
detail here. They will be described in a separate document because
working with libraries requires additional explanations.

The following sections provide a few small LemonenLang programs with
input validation.

### 5.1. Checking Whether a Number Is Divisible by 2

This function checks whether the given value is divisible by 2 without
a remainder. If the value is not a number and cannot be converted to a
number, the function returns `null`.

```lmn
func divisibility_by_two(num) {
    if(lmtype(num) == "NUM" || num.isnum@) {
        num_val = lmtod(num)
        if(num_val % 2 == 0) {
            return true
        }else {
            return false
        }
    }else {
        return null
    }
}
```

Example calls:

| Call | Result |
|---|---|
| `divisibility_by_two(10)` | `true` |
| `divisibility_by_two("10")` | `true` |
| `divisibility_by_two("abc")` | `null` |
| `divisibility_by_two(9)` | `false` |

### 5.2. Calculator Function

The calculator takes an operator and two values. It supports the
operators `+`, `-`, `/`, `*`, and `%`. If the operator or arguments are
invalid, or if division or modulo by zero is attempted, the function
returns `null`.

```lmn
func calculator(op,n1,n2) {
    if(lmtype(op) == "STR" && (op == "+" || op == "-" || op == "/" ||
    op == "*" || op == "%")) {
        if(n1.isnum@ && n2.isnum@) {
            if((op == "/"  || op == "%") && n2 == 0) {
                return null
            }else {
                ev_val = lmtos(n1) + " " + op + " " + lmtos(n2)
                return lemonen(ev_val)
            }
        }else {
            return null
        }
    }else {
        return null
    }
}
```

Example calls:

| Call | Result |
|---|---:|
| `calculator("+",5,5)` | `10` |
| `calculator("/",5,0)` | `null` |
| `calculator("%",5,0)` | `null` |
| `calculator("*",5,0)` | `0` |
| `calculator("*","a","b")` | `null` |
| `calculator(5,5,5)` | `null` |

### 5.3. Counting Vowels

This function counts Russian vowels in a string. It accepts only a
string value; for any other data type, it returns `null`. An empty
string produces `0`.

```lmn
// Note: works only with the Russian alphabet
func count_vowels(text) {
    if(lmtype(text) != "STR") {
        return null
    }
    if(lmlen(text) == 0) {
        return 0
    }
    vowels = [
        "А","а","е","Е","Ё","ё","и","И","О",
        "о","ы","Ы","у","У","Э","э","ю","Ю",
        "Я","я"
    ]
    count = 0
    i = 0
    len_text = lmlen(text)
    fastgo({
        for(k = 0;k < lmlen(vowels); k++) {
            if(text[i] == vowels[k]) {
                count++
            }
        }
        i++
    },len_text)
    return count
}
```

Example calls:

| Call | Result |
|---|---:|
| `count_vowels("Привет мир!")` | `3` |
| `count_vowels("500000")` | `0` |
| `count_vowels(3232)` | `null` |
| `count_vowels({})` | `null` |
| `count_vowels("ааааа")` | `5` |
| `count_vowels("")` | `0` |

These examples demonstrate how functions, conditions, loops, type
checks, and data conversion can be combined to solve small tasks.
