I'm trying to learn/practice/prepare for an upcoming embedded role that I believe may need to follow safety-critical 
practices. I'm going to try and stick to following some MISRA guidelines, including:

* Avoiding dynamic memory
* Using fixed-width types everywhere
* Avoiding recursion
* Checking every return value (or explicitly ignoring with `(void)`)
* Bounding every loop
* Try to keep one `return` per function

## Deviations
- **Rule 21.6 (stdio):** Required to read puzzle input and print answers.