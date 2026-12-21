# Assignment 7: Campus Directory Sorting — Merge Sort or Heapsort 

## Student

- Name: Alexander Reynolds
- Course: CIS-277-B010.2026FA

## Design

### Initial Plan

I will adapt the provided merge sort example to work with a vector of room records instead of numbers. I will recursively divide the vector into smaller ranges and use a temporary buffer to merge the records back together in the proper order. 
I will create a comparison function that uses string comparison operators to determine which location comes first alphabetically. If locations are equal, the function will compare their numerical IDs instead. During each merge, I will use this function to determine which record to copy into the buffer next. 

### Initial Predictions

| Input ID |	Input location |	Predicted ID | Predicted location |
|---|---|---|---|
| 24 |	Computer Lab |	11 |	Cafeteria |
| 31 |	Library |	24 | Computer Lab |
| 17 |	Tutoring |	10 | Library |
| 10 |	Library |	31 | Library |
| 11 |	Cafeteria |	17 | Tutoring |

I predict that Cafeteria(11) will come first because it is first alphabetically, followed by Computer Lab(24) as it is next alphabetically. As Library is the next alphabetically it will come next, but as there are 2 IDs with the location Library, the smaller ID Library(10) will come first, followed by Library(31). Finally Tutoring(17) will be at the end because it is last alphabetically.

### Modifications to Initial Plan

The final implementation follows my initial plan without any major changes. Instead of creating a new buffer for each merge, a single temporary buffer is allocated and reused throughout the recursive merge sort. Whenever 2 comparison keys are equal the left record is selected to maintain stability. Checks were added to handle empty and single-record vectors, as well as loops to copy any remaining records after either half has been exhausted. 

## How to Compile and Run

Use a C++23-capable compiler and Python 3. Open a terminal in the root of the repository.

Compile the demo and student tests:

```bash
g++ -std=c++23 -Wall -Wextra -pedantic main.cpp CampusSort.cpp -o directory_demo
g++ -std=c++23 -Wall -Wextra -pedantic -I. tests/student_tests.cpp CampusSort.cpp -o student_tests
```

### Linux/macOS

```bash
./directory_demo
./student_tests
python3 validate.py
```

### Windows PowerShell (GCC)

```powershell
.\directory_demo.exe
.\student_tests.exe
python validate.py
```


## Tests and Results

### Student Test Results

Both programs were compiled using GCC with the required C++23 flags in MSYS2. The provided public validator was run separately using Python 3. Both programs and the validator completed successfully with exit codes of 0.
Each student test checks the number of records, room IDs, and location names against the expected output. Each record is represented as an (ID, Location) pair. MAX represents the maximum value of an unsigned integer.

| Test | Expected Output | Actual Output | Result |
|---|---|---|---|
| Five-record example | (11, Cafeteria), (24, Computer Lab), (10, Library), (31, Library), (17, Tutoring) | (11, "Cafeteria"), (24, "Computer Lab"), (10, "Library"), (31, "Library"), (17, "Tutoring") | PASS |
| Empty vector | Empty vector | Empty Vector | PASS |
| One room | (42, Admissions) | (42, Admissions) | PASS |
| Already sorted | (11, Cafeteria), (24, Computer Lab), (10, Library), (31, Library), (17, Tutoring) | (11, "Cafeteria"), (24, "Computer Lab"), (10, "Library"), (31, "Library"), (17, "Tutoring") | PASS |
| Reverse sorted | (11, Cafeteria), (24, Computer Lab), (10, Library), (31, Library), (17, Tutoring) | (11, "Cafeteria"), (24, "Computer Lab"), (10, "Library"), (31, "Library"), (17, "Tutoring") | PASS |
| Empty name and ID zero | (0, ""), (5, ""), (3, Gym), (8, Gym) | (0, ""), (5, ""), (3, "Gym"), (8, "Gym") | PASS |
| Numeric tie-breaking | (0, Library), (2, Library), (10, Library), (MAX, Library) | (0, "Library"), (2, "Library"), (10, "Library"), (4294967295, "Library") | PASS |
| Capitalization, spaces and prefixes | (9, " Lab"), (6, "LAB"), (7, "Lab"), (2, "Lab "), (1, "Labs"), (4, "lab") | (9, " Lab"), (6, "LAB"), (7, "Lab"), (2, "Lab "), (1, "Labs"), (4, "lab") | PASS |

### Program Execution Results

| Program | Expected Result | Actual Result | Exit Code |
|---|---|---|---|
| Directory Demo | Records printed in the predicted order | Records printed in the predicted order | 0 |
| Student Tests | 8/8 tests passed | 8/8 tests pass | 0 |
| Public Validator | All 8 public tests passed | All 8 tests pass | 0 |

## Analysis

### 1. Trace 1 Step

Left Run: Computer Lab(24), Library(31)
Right run: Cafeteria(11), Library(10), Tutoring(17)

| Step | Left Front | Right Front | Selected Record | Reason |
|---|---|---|---|---|
| 1 | Computer Lab(24) | Cafeteria(11) | Cafeteria(11) | Comes first alphabetically |
| 2 | Computer Lab(24) | Library(10) | Computer Lab(24) | Comes first alphabetically |
| 3 | Library(31) | Library(10) | Library(10) | Same location, smaller ID |
| 4 | Library(31) | Tutoring(17) | Library(31) | Comes first alphabetically |
| 5 | Empty | Tutoring(17) | Tutoring(17) | Remaining record |

Merged Run: Cafeteria(11), Computer Lab(24), Library(10), Library(31), Tutoring(17)

As both runs are already sorted, comparing the first remaining record of each run allows the algorithm to select the smallest remaining record. This maintains the correct ordering as records are copied into the buffer. Once one run is exhausted, the remaining records from the other run are copied into the buffer using while loops. The final for loop copies the merged records back into the original vector.

### 2. Explain the Tie

A stable sorting algorithm preserves the original relative order of records with equal comparison keys. If the records were sorted by location alone, Library(31) would stay before Library(10), as that is the order they originally appeared. 
My implementation of merge sort guarantees stability because when 2 records have equal comparison keys, the record from the left run is selected first. 
However, as the assignment has both Location names and numerical IDs to be compared, and both have the same location of Library, Ids are compared instead. Library(10) is placed before Library(31) as 10 is smaller than 31. This does not violate stability as their full comparison keys are not equal. 

### 3. Account for the cost

Merge sort has a worst-case comparison complexity of O(n log n). The recursive calls in mergeRange() divide the vector in half, leading to O(log n) levels of recursion. The first while loop compares the front records of both sorted runs, performing at most n comparisons across each level. Combining these gives a worst-case complexity of O(n log n).
The temporary buffer created in sortRooms() requires O(n) extra storage, and is reused throughout the sorting process. The recursive call stack requires an additional O(log n) space. Combining these gives O(n + log n), which simplifies to O(n) extra space.
### 4. Connect to Assignment 6

The hash table from Assignment 6 is useful because it allows room locations to be looked up by their IDs without searching the entire directory. However, the hash function determines which bucket a record belongs to based on its ID rather than its location name. Because of this, printing the directory in a hash-bucket order would make it difficult to find locations by name. 
Merge sort solves this by organizing the records alphabetically by location. While the hash table is useful for looking up individual rooms, the sorted vector is more useful for displaying the entire directory in an easily viewable order. 

## AI Use and Source Attribution
My merge sort implementation was adapted from the example provided in Assignment 7. I modified the example to sort room records instead of numbers, and use a comparison function that compares both location names and numerical IDs. I used Assignment 6 as a reference, but no files were directly reused.
ChatGPT was used to assist in creating CampusSort.cpp, main.cpp, and student_tests.cpp. When implementing student_tests.cpp the original file would just output a generic pass or fail state, so I modified this file to actually output results from the tests done. I verified the implementation by reviewing the code, and compiling and running the programs with MSYS2. All results matched the expected results, and all 8 public validator tests passed.
