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
