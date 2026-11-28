# Project C++ — CS214

## Saleh Misbah Management System

A C++17 console application for managing prayer bead inventory, sales, maintenance and reorder priorities.

### Data structures
- Singly linked list for products.
- Hash table (`unordered_map`) for ID lookup.
- Manually implemented binary min-heap for reorder priority.
- Vectors for sales and maintenance.

### Run locally
```sh
g++ -std=c++17 -Wall -Wextra -pedantic Saleh_Misbah.cpp -o misbah
./misbah
```
On Windows, run `misbah.exe` after compilation. The application creates `products.txt`, `sales.txt` and `maintenance.txt` in its working directory when saving.

### Files
- [C++ source](Saleh_Misbah.cpp)
- [Actual sample output](Code_Output.txt)
- [Project overview page](index.html)

The overview page is documentation; the C++ application runs in a local terminal, not in the browser. The course presentation is submitted separately.
