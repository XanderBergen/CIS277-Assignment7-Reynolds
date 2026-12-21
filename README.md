# Assignment 7: Campus Directory Sorting — Merge Sort or Heapsort 

## Student

- Name: Alexander Reynolds
- Course: CIS-277-B010.2026FA

## Design

I will adapt the provided merge sort example to work with a vector of room records instead of numbers. I will recursively divide the vector into smaller ranges and use a temporary buffer to merge the records back together in the proper order. 
I will create a comparison function that uses string comparison operators to determine which location comes first alphabetically. If locations are equal, the function will compare their numerical IDs instead. During each merge, I will use this function to determine which record to copy into the buffer next. 

| Input ID |	Input location |	Predicted ID | Predicted location |
|---|---|---|---|
| 24 |	Computer Lab |	11 |	Cafeteria |
| 31 |	Library |	24 |	Computer Lab |
| 17 |	Tutoring |	10 |	Library |
| 10 |	Library |	31 |	Library |
| 11 |	Cafeteria |	17 |	Tutoring |

I predict that Cafeteria(11) will come first because it is first alphabetically, followed by Computer Lab(24) as it is next alphabetically. As Library is the next alphabetically it will come next, but as there 2 IDs with the location Library, the smaller ID Library(10) will come first, followed by Library(31). Finally Tutoring(17) will be at the end because it is last alphabetically.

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

Each student test checks the number of records, room IDs, and location names against the expected output. Each record is represented as an (ID, Location) pair. MAX represents the maximum value of an unsigned integer.

| Test | Expected Output | Actual Output | Result |
|---|---|---|---|
| Five-record example | (11, Cafeteria), (24, Computer Lab), (10, Library), (31, Library), (17, Tutoring) | | |
| Empty vector | Empty vector | | |
| One room | (42, Admissions) | | |
| Already sorted | (11, Cafeteria), (24, Computer Lab), (10, Library), (31, Library), (17, Tutoring) | | |
| Reverse sorted | (11, Cafeteria), (24, Computer Lab), (10, Library), (31, Library), (17, Tutoring) | | |
| Empty name and ID zero | (0, ""), (5, ""), (3, Gym), (8, Gym) | | |
| Numeric tie-breaking | (0, Library), (2, Library), (10, Library), (MAX, Library) | | |
| Capitalization, spaces and prefixes | (9, " Lab"), (6, "LAB"), (7, "Lab"), (2, "Lab "), (1, "Labs"), (4, "lab") | | |

### Program Execution Results

| Program | Expected Result | Actual Result | Exit Code |
|---|---|---|---|
| Directory Demo | Records printed in the predicted order | Records printed in the predicted order | 0 |
| Student Tests | 8/8 tests passed | | 0 |
| Public Validator | All 8 public tests passed | | 0 |

## Analysis
