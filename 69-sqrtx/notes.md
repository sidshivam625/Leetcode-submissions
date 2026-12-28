**BS-10. Finding Sqrt of a number using Binary Search** — *take U forward*
[http://www.youtube.com/watch?v=Bsv3FPUX_BA](http://www.youtube.com/watch?v=Bsv3FPUX_BA)

## Problem Statement

* **Goal:** Given an integer $n$, return the **floor** of its square root ($\lfloor \sqrt{n} \rfloor$) [[00:29](https://www.youtube.com/watch?v=Bsv3FPUX_BA&t=29)].
* Examples: $n = 25 \rightarrow 5$, $n = 30 \rightarrow 5$, $n = 35 \rightarrow 5$, $n = 36 \rightarrow 6$.


* **Why not built-in functions?** While `Math.sqrt` (Java) or `sqrt` (C++) solve this directly, learning the binary search approach introduces the **Binary Search on Answers** pattern used across many harder problems [[01:18](https://www.youtube.com/watch?v=Bsv3FPUX_BA&t=78)].

## 1. Naive Approach (Linear Search)

* Iterate $i$ from $1$ to $n$, tracking the largest value where $i \times i \le n$ [[01:33](https://www.youtube.com/watch?v=Bsv3FPUX_BA&t=93)].
* Maintain `ans = 1`. For each $i$:
* If $i \times i \le n$, update `ans = i` [[03:08](https://www.youtube.com/watch?v=Bsv3FPUX_BA&t=188)].
* Otherwise, `break` immediately since any larger integer will also exceed $n$ [[03:25](https://www.youtube.com/watch?v=Bsv3FPUX_BA&t=205)].


* **Example ($n = 28$):** $1$ through $5$ satisfy $i \times i \le 28$. At $i = 6$, $6 \times 6 = 36$ exceeds $28$, so the loop breaks and returns $5$ [[02:03](https://www.youtube.com/watch?v=Bsv3FPUX_BA&t=123)].
* **Time Complexity:** Approximately $O(n)$ as described in the walkthrough [[12:41](https://www.youtube.com/watch?v=Bsv3FPUX_BA&t=761)].

## 2. Optimal Approach (Binary Search on Answers)

* **Core Observation:** The search space splits into two contiguous zones—values up to the answer are **possible** ($i \times i \le n$), and every value beyond it is **not possible** ($i \times i > n$) [[04:03](https://www.youtube.com/watch?v=Bsv3FPUX_BA&t=243)]. Whenever you have this possible/not-possible split and need the maximum (or minimum) valid value, you can apply binary search directly on the answer range [[04:58](https://www.youtube.com/watch?v=Bsv3FPUX_BA&t=298)].
* **Search Space:** Set `low = 1` and `high = n` (no array required) [[05:22](https://www.youtube.com/watch?v=Bsv3FPUX_BA&t=322)].

### Dry Run ($n = 28$)

| Step | `low` | `high` | `mid` | `mid * mid` vs. 28 | Action |
| --- | --- | --- | --- | --- | --- |
| 1 | 1 | 28 | 14 | 196 (exceeds 28) | Eliminate right half $\rightarrow$ `high = 13` [[06:49](https://www.youtube.com/watch?v=Bsv3FPUX_BA&t=409)] |
| 2 | 1 | 13 | 7 | 49 (exceeds 28) | Eliminate right half $\rightarrow$ `high = 6` [[07:09](https://www.youtube.com/watch?v=Bsv3FPUX_BA&t=429)] |
| 3 | 1 | 6 | 3 | 9 (valid) | Store `ans = 3`, search right for larger $\rightarrow$ `low = 4` [[07:49](https://www.youtube.com/watch?v=Bsv3FPUX_BA&t=469)] |
| 4 | 4 | 6 | 5 | 25 (valid) | Update `ans = 5`, search right for larger $\rightarrow$ `low = 6` [[09:05](https://www.youtube.com/watch?v=Bsv3FPUX_BA&t=545)] |
| 5 | 6 | 6 | 6 | 36 (exceeds 28) | Eliminate right half $\rightarrow$ `high = 5` (loop ends) [[10:08](https://www.youtube.com/watch?v=Bsv3FPUX_BA&t=608)] |

### Implementation & Edge Cases

```cpp
int floorSqrt(int n) {
    int low = 1, high = n;
    while (low <= high) {
        long long mid = (low + high) / 2;
        long long val = mid * mid;
        if (val <= n) {
            low = mid + 1;   // Possible answer; look for a larger one
        } else {
            high = mid - 1;  // Exceeds n; eliminate right half
        }
    }
    return high; // You can also track and return a separate `ans` variable
}

```

* **Why `high` holds the answer:** Initially, `low` starts in the *possible* zone and `high` starts in the *not possible* zone. As they cross, they swap roles—`low` ends at the first *not possible* value, and `high` ends at the largest *possible* value [[11:31](https://www.youtube.com/watch?v=Bsv3FPUX_BA&t=691)]. You can return either `high` or an explicitly tracked `ans` variable [[13:55](https://www.youtube.com/watch?v=Bsv3FPUX_BA&t=835)].
* **Preventing Overflow:** Use `long long` for `mid` and `mid * mid`. If $n$ is large (e.g., $10^9$), squaring `mid` in a 32-bit integer will overflow and produce a wrong answer [[16:20](https://www.youtube.com/watch?v=Bsv3FPUX_BA&t=980)].

## Key Takeaway: Recognizing the Pattern

Use **Binary Search on Answers** whenever a problem meets two criteria [[14:06](https://www.youtube.com/watch?v=Bsv3FPUX_BA&t=846)]:

1. You know the **range** within which the answer must lie (e.g., $1$ to $n$) [[15:35](https://www.youtube.com/watch?v=Bsv3FPUX_BA&t=935)].
2. You are asked to find the **maximum** or **minimum** integer that satisfies a specific check condition (here, the maximum integer whose square is less than or equal to $n$) [[15:12](https://www.youtube.com/watch?v=Bsv3FPUX_BA&t=912)].
