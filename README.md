Large-Scale Seating Arrangement Analyzer
C Language DSA Project — Practical Application of 2D Array and Sparse Matrix

Student	Details
Name	Faheem Khan
Student ID	25EACAD030
Project	Large-Scale Seating Arrangement Analyzer
Language	C
DSA Topics	2D Array, Sparse Matrix


Project Overview
This program is designed to manage seating arrangements for a cinema, auditorium, or event hall. The user can define the hall size and then view, reserve, or cancel seats. The program also generates a report of all reserved seats.

Reservations are not saved permanently. Every time the program starts, all seats are initialized as available.
Project Objectives
- Store the seating arrangement using a 2D Array.
- Reserve and cancel seat bookings.
- Display available and reserved seats on a seating map.
- Show only reserved seat coordinates in a sparse matrix report.
- Calculate total seats, available seats, reserved seats, and occupancy percentage.
DSA Concepts Explained
1. 2D Array — Seating Map
A 2D Array is like a table with rows and columns. In this project:
- Each row represents a row in the hall.
- Each column represents a seat in that row.
        Seat1  Seat2  Seat3  Seat4
Row1      0      1      0      0
Row2      0      0      0      0
Row3      1      0      0      0

- 0 means the seat is available.
- 1 means the seat is reserved.
Since C arrays start from index 0, when the user selects Row 1, Seat 2, the program accesses:
seats[0][1]

2. Sparse Matrix — Reserved Seat Report
When most seats are empty and only a few are reserved, it is more efficient to display only the reserved seat locations.

Example:
(1, 2)
(3, 1)

This means:
- Row 1 Seat 2 is reserved.
- Row 3 Seat 1 is reserved.
The program uses the 2D Array to store seat status, while the Sparse Matrix report displays only the reserved seat coordinates.
Program Features
- Supports 1 to 500 rows and 1 to 500 seats per row.
- Displays the complete seating arrangement.
- . represents an available seat.
- X represents a reserved seat.
- Reserve any available seat.
- Cancel any existing reservation.
- Prevents duplicate reservations and invalid cancellations.
- Generates a sparse matrix report of reserved seats.
- Displays reserved and available seat counts for every row.
- Calculates total seats and occupancy percentage.
- Rejects invalid menu choices and seat numbers.
Menu Options
Option	Function
1	Display seating arrangement
2	Reserve a seat
3	Cancel a reservation
4	Display sparse matrix report
5	Exit the program


Program Workflow
1. The program asks the user to enter the number of rows and seats per row.
2. A 2D seating array is created based on these values.
3. Initially, every seat is marked as 0 (available).
4. The user selects an option from the menu.
5. Reserving a seat changes its value from 0 to 1.
6. Canceling a reservation changes its value from 1 to 0.
7. The program scans the seating array to display the seating map or sparse report.
8. Before exiting, all dynamically allocated memory is released.
Report Calculations
Total Seats = Rows × Seats per Row

Available Seats = Total Seats − Reserved Seats

Occupancy Percentage =
(Reserved Seats ÷ Total Seats) × 100

Example
If there are:
- 3 rows
- 4 seats per row
Then:
Total Seats = 3 × 4 = 12

Reserved Seats = 3

Available Seats = 9

Occupancy = 25%

Example Run
Number of rows: 3
Seats per row: 4

Choose an option (1-5): 2

Enter row number: 1
Enter seat number: 2

Seat R1-S2 reserved successfully.

Seating Map
        1   2   3   4

Row 1   .   X   .   .

Row 2   .   .   .   .

Row 3   .   .   .   .

Sparse Matrix Report
(1, 2)

How to Compile and Run
Linux / macOS (GCC)
Open the terminal in the project folder and run:
gcc seating_analyzer.c -o seating_analyzer

./seating_analyzer

Windows (MinGW GCC)
gcc seating_analyzer.c -o seating_analyzer.exe

seating_analyzer.exe

Project Files
- seating_analyzer.c — Complete C source code
- README.md — Project documentation
- seating_analyzer_infographic.svg — Visual summary of the project
Time and Space Complexity
Assume:
- R = Number of Rows
- C = Number of Seats per Row
Operation	Complexity
Reserve a Seat	O(1)
Cancel a Seat	O(1)
Display Seating Map	O(R × C)
Generate Sparse Report	O(R × C)
Memory Usage	O(R × C)


Future Improvements
- Save reservations to a file and load them in future runs.
- Store customer names or booking IDs with reservations.
- Add different seat categories and pricing.
- Support multiple seating plans based on date and show time.
Project Prepared by:
Faheem Khan
Student ID: 25EACAD030
