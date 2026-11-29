#  Large-Scale Seating Arrangement Analyzer

> **C Language DSA Project** — 2D Array aur Sparse Matrix ka practical use

| Student | Details |
|---|---|
| **Name** | Faheem Khan |
| **Student ID** | 25EACAD030 |
| **Project** | Large-Scale Seating Arrangement Analyzer |
| **Language** | C |
| **DSA Topics** | 2D Array, Sparse Matrix |

---

##  Project ka overview

Yeh program cinema, auditorium ya event hall ki seats manage karne ke liye banaya gaya hai. User hall ka size set karta hai, phir seats dekh, reserve, ya cancel kar sakta hai. Program reserved seats ki report bhi dikhata hai.

Program band hone par reservations save nahi rehti. Har nayi run mein hall ki seats phir se khaali hoti hain.

## Project ke goals

- Hall ki rows aur seats ko 2D Array mein rakhna.
- Seat reservation aur cancellation karna.
- Available aur reserved seats ko map par dikhana.
- Sirf reserved seats ki coordinates sparse report mein dikhana.
- Total seats, available seats aur occupancy percentage nikalna.

##  DSA concepts simple words mein

### 1. 2D Array — Hall ka seat map

2D Array ek table jaisa hota hai: ismein rows aur columns hote hain. Is project mein row hall ki row hai aur column us row ki seat hai.

```text
        Seat 1  Seat 2  Seat 3  Seat 4
Row 1      0       1       0       0
Row 2      0       0       0       0
Row 3      1       0       0       0
```

- `0` ka matlab seat available hai.
- `1` ka matlab seat reserved hai.
- C array ka index `0` se start hota hai. Isliye user ke Row 1, Seat 2 ko program `seats[0][1]` ke roop mein access karta hai.

### 2. Sparse Matrix — Sirf reserved seats ki list

Jab hall mein khaali seats zyada aur reserved seats kam hon, toh reserved seats ki positions ki list banana useful hota hai. Is report mein har reserved seat ko `(row, seat)` ke roop mein dikhaya jata hai.

```text
(1, 2)
(3, 1)
```

Iska matlab Row 1 Seat 2 aur Row 3 Seat 1 reserved hain. Program seat status ke liye 2D Array use karta hai; sparse report grid mein se sirf reserved seats print karti hai.

##  Program ke features

- Hall mein **1 se 500 rows** aur har row mein **1 se 500 seats** set kar sakte hain.
- Seating map dekh sakte hain: `.` available seat hai aur `X` reserved seat.
- Available seat reserve kar sakte hain.
- Reserved seat ki booking cancel kar sakte hain.
- Pehle se reserved ya khaali seat ko dobara process karne par message milta hai.
- Sparse report mein reserved seats ki coordinates dekh sakte hain.
- Har row ke reserved aur available seats ka count dekh sakte hain.
- Total seats aur occupancy percentage dekh sakte hain.
- Program invalid menu aur seat numbers ko reject karta hai.

##  Menu options

| Option | Kaam |
|---|---|
| `1` | Seating arrangement ka map dekhein |
| `2` | Ek seat reserve karein |
| `3` | Reservation cancel karein |
| `4` | Sparse matrix report dekhein |
| `5` | Program se exit karein |

##  Program kaise kaam karta hai?

1. Program user se hall ki rows aur har row ki seats poochta hai.
2. Dono numbers ke basis par 2D seating array banata hai.
3. Shuru mein har seat `0`, yaani available hoti hai.
4. Menu se user apna action choose karta hai.
5. Reservation par seat value `0` se `1` hoti hai; cancellation par `1` se `0`.
6. Map ya report dikhane ke liye program rows aur seats ko scan karta hai.
7. Exit par allocated memory free hoti hai aur program band ho jata hai.

##  Report ki calculations

```text
Total seats       = rows × seats per row
Available seats   = total seats − reserved seats
Occupancy percent = reserved seats ÷ total seats × 100
```

**Example:** 3 rows × 4 seats = 12 total seats. Agar 3 seats reserved hain, toh 9 available seats aur 25% occupancy hogi.

##  Example run

```text
Number of rows: 3
Seats per row: 4

Choose an option (1-5): 2
Enter row number: 1
Enter seat number: 2
Seat R1-S2 reserved successfully.
```

Seating map kuch aisa dikhega:

```text
        1   2   3   4
Row 1   .   X   .   .
Row 2   .   .   .   .
Row 3   .   .   .   .
```

Sparse report mein reserved seat yoon dikhegi:

```text
(1, 2)
```

##  Compile aur run kaise karein?

### GCC ke saath Linux / macOS

Source file ke folder mein terminal kholkar:

```bash
gcc seating_analyzer.c -o seating_analyzer
./seating_analyzer
```

### Windows par MinGW GCC

```bash
gcc seating_analyzer.c -o seating_analyzer.exe
seating_analyzer.exe
```

##  Project files

- `seating_analyzer.c` — complete C program.
- `README.md` — project ki yeh guide.
- `seating_analyzer_infographic.svg` — project ka visual summary.

##  Time aur space

Maan lo `R` rows hain aur har row mein `C` seats hain:

- Ek seat reserve ya cancel karna: **O(1)**.
- Poora map dikhana: **O(R × C)**.
- Sparse report banana: **O(R × C)**, kyunki program grid scan karta hai.
- 2D seat array ki memory: **O(R × C)**.

##  Future improvements

- Reservations ko file mein save karke next run mein load karna.
- Har booking ke saath customer ka naam ya booking ID rakhna.
- Seat categories aur alag prices add karna.
- Date aur show-time ke hisaab se alag seating plans banana.

---

**Project prepared by Faheem Khan | 25EACAD030**

