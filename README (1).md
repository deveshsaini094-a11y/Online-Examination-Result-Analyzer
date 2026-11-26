# Online Examination Result Analyzer

A menu-driven console project in **C** that stores students' subject-wise marks, calculates results, searches marksheets and ranks students. Built as a DSA project using **Arrays, Sorting and Searching**.

---

## Team Members and Work Distribution

| # | Member | Module | Functions | DSA Concept |
|---|--------|--------|-----------|-------------|
| 1 | **Devesh Saini** | Module 1: Result Data Entry | `dataEntry()`, `rollExists()` | 2D Arrays, input validation |
| 2 | **Dhanraj Mehra** | Module 2: Result Calculation | `calculateResults()`, `showAllResults()` | Array traversal |
| 3 | **Dhirendra Pratap Singh** | Module 3: Search | `searchModule()`, `printMarksheet()`, `sortIndexByRoll()`, `binarySearchRoll()`, `sameName()` | Insertion Sort, Binary Search, Linear Search |
| 4 | **Dhruv Khadunkar** | Module 4: Analysis and Ranking | `rankStudents()`, `subjectAnalysis()`, `overallPassPercentage()`, `analysisMenu()` | Bubble Sort, min/max/average |

**Shared work:** `main()` menu, testing, documentation and the final report were done together by all four members.

---

## Module Details

### Module 1: Result Data Entry (Devesh Saini)
- Marks are stored subject-wise in a 2D array `marks[MAX][SUB]` (rows = students, columns = subjects).
- Marks must be between **0 and 100**. Invalid input is asked again.
- Duplicate roll numbers are rejected.

### Module 2: Result Calculation (Dhanraj Mehra)
- Calculates **total**, **percentage**, **grade** and **pass/fail** for every student.
- A student fails if marks in **any one subject are below 33**.
- Grade scale:

| Percentage | Grade |
|------------|-------|
| 90 and above | A+ |
| 80 to 89 | A |
| 70 to 79 | B |
| 60 to 69 | C |
| 45 to 59 | D |
| Below 45 (but passed) | E |
| Failed | F |

### Module 3: Search (Dhirendra Pratap Singh)
- **Search by roll number:** the roll numbers are first sorted with Insertion Sort, then found using **Binary Search**.
- **Search by name:** **Linear Search**, not case-sensitive.
- Shows the full marksheet (subject marks, total, percentage, grade, result).

### Module 4: Analysis and Ranking (Dhruv Khadunkar)
- Sorts students by total marks (highest first) using **Bubble Sort** and prints the rank list. Equal totals get the same rank.
- Subject-wise **topper**, **highest**, **lowest** and **average** marks.
- **Pass percentage**, both overall and subject-wise.

---

## Data Structures Used

```c
int  roll[MAX];
char name[MAX][30];
int  marks[MAX][SUB];   // 2D array
int  total[MAX];
float perc[MAX];
char grade[MAX][3];
int  passed[MAX];
```

Sorting is done on an **index array** (`idx[]`), so the original data stays in sync (name, roll and marks never get mixed up).

---

## How to Run

```bash
gcc result_analyzer.c -o result_analyzer
./result_analyzer
```

On Windows:
```bash
gcc result_analyzer.c -o result_analyzer.exe
result_analyzer.exe
```

---

## Sample Menu

```
=====================================
  ONLINE EXAMINATION RESULT ANALYZER
=====================================
1. Result Data Entry
2. Show All Results (Calculation)
3. Search Result
4. Analysis & Ranking
0. Exit
```

---

## Configuration

| Constant | Default | Meaning |
|----------|---------|---------|
| `MAX` | 100 | Maximum number of students |
| `SUB` | 5 | Number of subjects |
| `PASS_MARKS` | 33 | Minimum marks needed in each subject |

Subjects: Maths, Physics, Chemistry, English, Computer (can be changed in the `subjects[]` array).

---

## Time Complexity

| Operation | Algorithm | Complexity |
|-----------|-----------|------------|
| Search by roll | Binary Search (after Insertion Sort) | O(log n) search, O(n²) sort |
| Search by name | Linear Search | O(n) |
| Rank list | Bubble Sort | O(n²) |
| Subject analysis | Single traversal per subject | O(n × SUB) |

---

## Files

- `result_analyzer.c`: complete source code
- `README.md`: project documentation
