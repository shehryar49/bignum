# bignum
A simple bignum implementation in C++ supporting DMAS + comparison( <, >, <=, >= ) operations

| Operation      | Algorithm                                           |
|----------------|-----------------------------------------------------|
| Addition       | Linear O(n) with carry flag                         |
| Subtraction    | Linear O(n) with borrow flag                        |
| Multiplication | Karatsuba's algorithm + a fallback O(n^2) algorithm |
| Division       | Shift Subtract Division                             |
| Comparison     | Linear O(n)                                         |
