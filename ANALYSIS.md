# Implementation Analysis of Big Integer Type in C++

## 1. Big Integer Representation

The C++ big integer data structure that I developed utilizes an array of 64 little-endian 32-bit limbs for a total fixed size of 2048 bits. I chose this structure because it closely mirrors computer hardware. All modern devices have registers that are 32 bits or larger. By storing the data in limbs instead of bytes, the number of steps for grade-school multiplication is reduced from $256^2$ to $64^2$. This is 16x fewer operations. Little-endian was used since the instructions use it as an example. I decided to make the structure fixed size to eliminate the complexities of dealing with heap allocation and management. For error handling, an enum holds error codes such as InvalidCharacter or Overflow to allow simple communication between functions. If an error occurs, the original data remains untouched.

## 2. Multiplication Algorithm

I opted to use grade-school multiplication since that was most familiar to me. For big integers $a$ and $b$ composed of 32-bit limbs, multiply each limb $a[i]$ by every $b[j]$ and add the product into $t[i+j]$ with a 64-bit carry. Limbs above the highest non-zero limb are skipped, so multiplication remains fast for small operands. To detect overflow, the resulting product is stored in an array of 128 limbs since no product will be greater than this. If any limb above limb 64 is nonzero, the multiplication function returns `BigintStatus::Overflow`. The complexity of the operation is ${\text{O(la} \times \text{lb)}}$ where $\text{la}$ and $\text{lb}$ are the number of limbs in each big integer.

## 3. Testing and Performance

### Correctness Testing

The big integer data structure is tested against known values in test_bigint.cpp. I utilized AI to supplement the test cases I came up with to ensure all edge cases were tested. These tests check a list of pairs against their known products, case-insensitivity, leading zeros, commutativity, conversion between string and big integer, and overflow boundary cases. The data structure is also tested against random operands of varying bit-length using Python multiplication for comparison. Running `make test` yields the following results:

```
./test_bigint.out
All 97 checks passed.
uv run python/check_python.py ./bigint_cli.out
seed=20261115: 6692 cases (1158 expected overflows), 0 mismatches
```

### Performance

#### Setup: 
* Microsoft Surface Laptop 7th Edition with Qualcomm Snapdragon X Plus (X1P-64-100) 
* Ubuntu 24.04.5 on Windows 11 (Build 26300) via WSL 2.6.3
* g++ 13.3.0 with flags: `-std=c++17 -O2 -Wall -Wextra -Wshadow`
* Python 3.12.3

#### Methodology:
Fixed size big integers of 256 bits, 512 bits, and 1024 bits were tested. Each size checked 5,000 passes over 1,000 pairs for a total of 5,000,000 multiplications per size. Only the multiplications were measured. The overhead for a Python loop is measured and subtracted. A total of 5 runs were recorded and averaged.

| Operand Size | C++ (ns / multiplication) | Python (ns / multiplication) | Speedup (Python / C++) |
| ------------ | ------------------------- | ---------------------------- | ---------------------- |
| 256 bits     | 96.1                      | 100.1                        | 1.04x                  |
| 512 bits     | 171.3                     | 353.0                        | 2.06x                  |
| 1024 bits    | 550.9                     | 806.0                        | 1.46x                  |

### Explanation

The results of my testing showed that C++ is faster than Python at 512 bits and 1024 bits, and about equal at 256 bits. However, the rate of speedup did not grow consistently. The greatest speedup between C++ and Python occurred at 512 bits. Additionally, the slowdown from doubling the operand size did not match my expectations. In theory, grade-school multiplication should be ${\text{O}(n^2)}$, but my results did not follow this pattern. For C++, from 256 to 512 bits there was only a 1.8x slowdown, and from 512 to 1024 bits the slowdown was 3.2x. Both of these numbers should have been closer to 4. Interestingly, for Python the slowdown was 3.5x and 2.3x for the same values. This is flipped from what the result was with C++. I do not have an explanation for this. Initially, I only tested 2,000 passes, but similar results prompted me to increase to 5,000 to rule out run-to-run variations as the cause. Based on documentation, Python is also using grade-school multiplication for numbers up to 70 30-bit digits, which all of the test cases met. This leads me to conclude that the differences in speed between C++ and Python at small sizes are likely due to fixed per-call costs such as looking for used limbs, zeroing the product buffer, and copying the result. With larger sized integers, the small difference between 32-bit limbs and 30-bit digits likely affected the overall speed of Python's implementation since more operations are needed. By using a variable-length array, a limb-count variable in the data structure, or 64-bit limbs I could have possibly improved the speed of my implementation.