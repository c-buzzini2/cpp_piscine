
#!/usr/bin/env python3

import subprocess
import random
import re
import sys

PROGRAM = "./PmergeMe"
TIMEOUT = 15

GREEN = "\033[92m"
RED = "\033[91m"
RESET = "\033[0m"

passed = 0
failed = 0

random.seed(42)


def test(name, values, valid=True):
    global passed, failed

    try:
        result = subprocess.run(
            [PROGRAM] + list(map(str, values)),
            capture_output=True,
            text=True,
            timeout=TIMEOUT
        )

        output = result.stdout
        error = result.stderr

        if result.returncode < 0:
            raise Exception(
                f"Terminated by signal {-result.returncode}"
            )

        if not valid:
            if "error" not in (output + error).lower():
                raise Exception("Expected an error message")

        else:
            if result.returncode != 0:
                raise Exception(
                    f"Unexpected exit code: {result.returncode}"
                )

            before_match = re.search(
                r"^Before:[ \t]*(.*)$", output, re.MULTILINE
            )

            after_match = re.search(
                r"^After:[ \t]*(.*)$", output, re.MULTILINE
            )

            if not before_match or not after_match:
                raise Exception("Missing Before/After output")

            before = list(map(int, before_match.group(1).split()))
            after = list(map(int, after_match.group(1).split()))
            expected = sorted(values)

            if before != values:
                raise Exception("Before output differs from input")

            if len(after) != len(expected):
                raise Exception(
                    f"Wrong size: {len(after)}, "
                    f"expected {len(expected)}"
                )

            if after != expected:
                raise Exception("Incorrect sorting")

            if "std::vector" not in output:
                raise Exception("Missing vector timing")

            if "std::deque" not in output:
                raise Exception("Missing deque timing")

        passed += 1
        print(f"{GREEN}[PASS]{RESET} {name}")

    except FileNotFoundError:
        print(f"{RED}Executable not found: {PROGRAM}{RESET}")
        sys.exit(1)

    except subprocess.TimeoutExpired:
        failed += 1
        print(f"{RED}[FAIL]{RESET} {name}: Timeout")

    except Exception as e:
        failed += 1
        print(f"{RED}[FAIL]{RESET} {name}: {e}")
        print("  Input:   ", values[:30])

        if valid:
            print("  Expected:", sorted(values)[:30])

        print("  Output:  ", result.stdout[:500])
        print("  Stderr:  ", result.stderr[:500])


# ----------------------------
# Basic tests
# ----------------------------

test("Single element", [1])
test("Two sorted elements", [1, 2])
test("Two reversed elements", [2, 1])
test("Three elements", [3, 1, 2])
test("Four elements", [4, 2, 1, 3])
test("Five elements", [5, 3, 1, 4, 2])

test("Already sorted", list(range(1, 21)))
test("Reverse sorted", list(range(20, 0, -1)))
test("Alternating values", [1, 10, 2, 9, 3, 8, 4, 7])

test("Large values", [2147483647, 1, 2147483646])
test("Non-consecutive values", [999, 42, 5000, 7])


# ----------------------------
# Duplicate tests
# ----------------------------

test("Two identical values", [5, 5])
test("All identical values", [7] * 20)
test("Mixed duplicates", [3, 1, 3, 2, 1, 2])
test("Many duplicates", random.choices(range(1, 10), k=100))


# ----------------------------
# Jacobsthal boundary tests
# ----------------------------

for n in [3, 5, 11, 21, 43, 85, 171]:
    for size in [n - 1, n, n + 1, 2*n - 1, 2*n, 2*n + 1]:
        values = random.sample(range(1, 100000), size)
        test(f"Boundary size {size}", values)


# ----------------------------
# Random tests
# ----------------------------

for size in range(1, 101):
    values = random.sample(range(1, 100000), size)
    test(f"Random size {size}", values)


# ----------------------------
# Stress tests
# ----------------------------

for size in [500, 999, 1000, 2999, 3000, 3001, 5000]:
    values = random.sample(range(1, 1000000), size)
    test(f"Stress test: {size} elements", values)

test("3000 sorted elements", list(range(1, 3001)))
test("3000 reversed elements", list(range(3000, 0, -1)))


# ----------------------------
# Invalid input tests
# ----------------------------

test("No arguments", [], False)
test("Negative number", [-1, 2, 3], False)
test("Negative in middle", [1, -2, 3], False)
test("Alphabetic input", ["abc", 2], False)
test("Mixed characters", ["12abc", 3], False)
test("Decimal number", ["1.5", 2], False)
test("Integer overflow", ["2147483648"], False)
test("Huge integer", ["999999999999999999999"], False)
test("Empty argument", [""], False)
test("Whitespace argument", [" "], False)
test("Invalid sign", ["++1"], False)


# ----------------------------
# Summary
# ----------------------------

print("\n" + "=" * 50)
print(f"Total tests: {passed + failed}")
print(f"{GREEN}Passed: {passed}{RESET}")
print(f"{RED}Failed: {failed}{RESET}")
print("=" * 50)

sys.exit(1 if failed else 0)
