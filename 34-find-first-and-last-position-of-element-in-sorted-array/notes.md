# **LeetCode 34 – Find First and Last Position of Element in Sorted Array**

**Problem:** Given a sorted array (possibly containing duplicates), find the starting and ending positions of a given target. If the target doesn't exist, return `[-1, -1]`.

Example:

```cpp
nums = [5, 7, 7, 8, 8, 10]
target = 8

Output = [3, 4]
```

## **1. Your approach – Two separate binary searches**

Your approach is to write two different functions:

- `bsmallest()` → Finds the first occurrence.
- `bslargest()` → Finds the last occurrence.

This is a good approach because each function has one specific responsibility.

### **A. Finding the first occurrence**

**Your code:**

```cpp
int bsmallest(vector<int>& nums, int target) {

    int min = -1;
    int low = 0;
    int high = nums.size()-1;

    while(low < high) {

        int mid = low + (high-low)/2;

        if(nums[mid] >= target) {
            high = mid;
        }
        else {
            low = mid+1;
        }
    }

    if(nums[low] == target) {
        min = low;
    }

    return min;
}
```

**Logic:**

Suppose:

```plaintext
nums = [1, 2, 2, 2, 3, 4]
target = 2
```

We want index `1`, not index `2` or `3`.

The important condition is:

```cpp
if(nums[mid] >= target)
    high = mid;
```

Why?

Even if we find the target, we don't stop. We continue searching towards the left because there might be another occurrence.

If the middle element is smaller than the target:

```cpp
low = mid + 1;
```

We eliminate the left half because all those elements are smaller.

**Why&#x20;**`while(low < high)`**?**

We maintain an interval that includes the possible answer.

When `low == high`, we have narrowed the search down to one candidate position.

We stop and check that position.

**Important:** This version finds the first occurrence, not just an exact match.

### **B. Finding the last occurrence**

**Your code:**

```cpp
int bslargest(vector<int>& nums, int target) {

    int max = -1;
    int low = 0;
    int high = nums.size()-1;

    while(low <= high) {

        int mid = low + (high-low)/2;

        if(nums[mid] <= target) {
            max = mid;
            low = mid+1;
        }
        else {
            high = mid-1;
        }
    }

    return max;
}
```

**Logic:**

Suppose:

```plaintext
nums = [1, 2, 2, 2, 3, 4]
target = 2
```

We want index `3`.

The important condition is:

```cpp
if(nums[mid] <= target) {
    max = mid;
    low = mid+1;
}
```

Why?

Whenever we find an element smaller than or equal to the target, we save its index and explore the right side.

We are trying to find a later occurrence.

If the middle element is greater than the target:

```cpp
high = mid-1;
```

We eliminate the right side because all those elements will also be greater.

**Why&#x20;**`while(low <= high)`**?**

We use the empty-interval approach here.

Whenever we process `mid`, we eliminate it from further consideration by moving to `mid + 1` or `mid - 1`.

We save the possible answer in `max`, so we don't lose it.

## **2. My alternative approach – Lower Bound and Upper Bound**

There is another way to think about this problem.

Instead of thinking about first and last occurrence separately, think about finding boundaries.

**First occurrence = Lower Bound**

Find the first position where:

```cpp
nums[mid] >= target
```

**Last occurrence = Upper Bound - 1**

Find the first position where:

```cpp
nums[mid] > target
```

Then subtract 1 from that position.

Why?

Consider:

```plaintext
nums = [1, 2, 2, 2, 3, 4]

             target = 2

Index:  0  1  2  3  4  5
Array:  1  2  2  2  3  4
           ↑        ↑
        First     Upper Bound
        position  position
```

- Lower bound = index `1`.
- Upper bound = index `4`.
- Last occurrence = `4 - 1 = 3`.

### **Code**

```cpp
class Solution {
public:
    vector<int> searchRange(vector<int>& nums, int target) {

        int first = lower_bound(nums.begin(), nums.end(), target) - nums.begin();

        int last = upper_bound(nums.begin(), nums.end(), target) - nums.begin() - 1;

        if(first == nums.size() || nums[first] != target)
            return {-1, -1};

        return {first, last};
    }
};
```

This uses the C++ STL binary search functions.

## **3. Most important binary search concepts from this problem**

These are the notes worth keeping for future binary search questions.

### **A. Two binary search templates**

**Template 1 – Search space includes both boundaries**

while (low <= high)

```cpp
while(low <= high) {
    int mid = low + (high-low)/2;

    if(condition) {
        // update answer if needed
        low = mid+1;
    }
    else {
        high = mid-1;
    }
}
```

- Used for exact search.
- Used when eliminating `mid` from the search space.
- Often saves a possible answer separately.

**Template 2 – Maintain a valid candidate interval**

while (low < high)

```cpp
while(low < high) {
    int mid = low + (high-low)/2;

    if(condition) {
        high = mid;
    }
    else {
        low = mid+1;
    }
}
```

- Used for lower bound.
- Keeps the possible answer inside the interval.
- Stops when only one candidate remains.

### **B. When to use&#x20;**`mid`**,&#x20;**`mid+1`**, and&#x20;**`mid-1`

| Situation                                        | Update         |
| ------------------------------------------------ | -------------- |
| `mid` might be the answer; search left           | `high = mid`   |
| `mid` might be the answer; search right          | `low = mid`\*  |
| `mid` is definitely not the answer; search left  | `high = mid-1` |
| `mid` is definitely not the answer; search right | `low = mid+1`  |

\*When using `low = mid`, choose the upper midpoint to guarantee progress. Otherwise, you can get an infinite loop.

### **C. Common mistakes to avoid**

1\. **Infinite loops:** Using `high = mid` with `while(low <= high)` can cause an infinite loop when `low == high`.

2\. **Wrong return variable:** In lower bound with `while(low < high)`, return `low`, not `high`.

3\. **Forgetting duplicates:** Finding the target once doesn't mean you've found its first or last occurrence.

4\. **Empty arrays:** Always consider `nums.empty()` before accessing `nums[low]`.

5\. **Unsigned underflow:** `nums.size()` returns an unsigned value. If the array is empty, `nums.size()-1` underflows. Handle the empty case first.

## **4. Quick revision table**

| Requirement      | Condition             | Movement               |
| ---------------- | --------------------- | ---------------------- |
| Exact search     | `nums[mid] == target` | Return mid             |
| First occurrence | `nums[mid] >= target` | Search left            |
| Last occurrence  | `nums[mid] <= target` | Search right           |
| Lower bound      | First `>= target`     | Search left when valid |
| Upper bound      | First `> target`      | Search left when valid |

## **5. The biggest takeaway**

Don't decide whether to use `low < high` or `low <= high` by memorising which problem uses which template.

Instead, ask:

1. Am I eliminating `mid` after checking it? Use `mid + 1` or `mid - 1`.
2. Could `mid` still be the answer? Keep it in the interval using `mid`.
3. Am I saving a possible answer separately, or keeping the answer inside the search interval?

**Your two-function approach is completely valid and has O(log n) time complexity.** I would recommend understanding your implementation thoroughly before relying on STL `lower_bound()` and `upper_bound()`. Those functions become much easier once you understand the boundary logic.
