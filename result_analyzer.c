/*
 * Online Examination Result Analyzer
 * DSA Concepts: 2D Arrays, Sorting (Bubble + Insertion), Searching (Linear + Binary)
 */

#include <stdio.h>
#include <string.h>
#include <ctype.h>

#define MAX 100          /* max students */
#define SUB 5            /* number of subjects */
#define PASS_MARKS 33    /* minimum marks per subject to pass */

char subjects[SUB][20] = {"Maths", "Physics", "Chemistry", "English", "Computer"};

int  n = 0;                      /* total students entered */
int  roll[MAX];
char name[MAX][30];
int  marks[MAX][SUB];            /* 2D array: student x subject */
int  total[MAX];
float perc[MAX];
char grade[MAX][3];
int  passed[MAX];                /* 1 = pass, 0 = fail */


/* ------------------------------------------------------------
   MODULE 1 : RESULT DATA ENTRY
   ------------------------------------------------------------ */

int rollExists(int r) {
    int i;
    for (i = 0; i < n; i++)
        if (roll[i] == r) return 1;
    return 0;
}

void dataEntry() {
    int count, i, j, r, m;

    printf("\nKitne students ka data enter karna hai? ");
    scanf("%d", &count);

    if (count <= 0 || n + count > MAX) {
        printf("Invalid count! (Max %d students, abhi %d entered hain)\n", MAX, n);
        return;
    }

    for (i = 0; i < count; i++) {
        printf("\n--- Student %d ---\n", n + 1);

        /* roll number (duplicate check) */
        do {
            printf("Roll No : ");
            scanf("%d", &r);
            if (r <= 0)
                printf("Roll number positive hona chahiye!\n");
            else if (rollExists(r))
                printf("Ye roll number already exist karta hai!\n");
        } while (r <= 0 || rollExists(r));
        roll[n] = r;

        printf("Name    : ");
        scanf(" %29[^\n]", name[n]);

        /* marks with validation (0 - 100) */
        for (j = 0; j < SUB; j++) {
            do {
                printf("%-10s marks (0-100): ", subjects[j]);
                scanf("%d", &m);
                if (m < 0 || m > 100)
                    printf("  Galat marks! 0 se 100 ke beech enter karo.\n");
            } while (m < 0 || m > 100);
            marks[n][j] = m;
        }
        n++;
    }
    printf("\nData successfully save ho gaya.\n");
}


/* ------------------------------------------------------------
   MODULE 2 : RESULT CALCULATION
   ------------------------------------------------------------ */

void calculateResults() {
    int i, j;
    for (i = 0; i < n; i++) {
        total[i] = 0;
        passed[i] = 1;

        for (j = 0; j < SUB; j++) {
            total[i] += marks[i][j];
            if (marks[i][j] < PASS_MARKS)
                passed[i] = 0;          /* ek subject me fail = fail */
        }
        perc[i] = (float) total[i] / SUB;   /* har subject 100 ka hai */

        if (!passed[i])          strcpy(grade[i], "F");
        else if (perc[i] >= 90)  strcpy(grade[i], "A+");
        else if (perc[i] >= 80)  strcpy(grade[i], "A");
        else if (perc[i] >= 70)  strcpy(grade[i], "B");
        else if (perc[i] >= 60)  strcpy(grade[i], "C");
        else if (perc[i] >= 45)  strcpy(grade[i], "D");
        else                     strcpy(grade[i], "E");
    }
}

void showAllResults() {
    int i;
    if (n == 0) { printf("\nPehle data enter karo!\n"); return; }
    calculateResults();

    printf("\n%-6s %-20s %6s %8s %6s %6s\n", "Roll", "Name", "Total", "Percent", "Grade", "Status");
    printf("------------------------------------------------------------\n");
    for (i = 0; i < n; i++) {
        printf("%-6d %-20s %6d %7.2f%% %6s %6s\n",
               roll[i], name[i], total[i], perc[i], grade[i],
               passed[i] ? "PASS" : "FAIL");
    }
}


/* ------------------------------------------------------------
   MODULE 3 : SEARCH
   ------------------------------------------------------------ */

void printMarksheet(int i) {
    int j;
    printf("\n==================== MARKSHEET ====================\n");
    printf("Roll No : %d\n", roll[i]);
    printf("Name    : %s\n", name[i]);
    printf("---------------------------------------------------\n");
    printf("%-12s %s\n", "Subject", "Marks");
    for (j = 0; j < SUB; j++)
        printf("%-12s %d/100  %s\n", subjects[j], marks[i][j],
               marks[i][j] < PASS_MARKS ? "(Fail)" : "");
    printf("---------------------------------------------------\n");
    printf("Total      : %d/%d\n", total[i], SUB * 100);
    printf("Percentage : %.2f%%\n", perc[i]);
    printf("Grade      : %s\n", grade[i]);
    printf("Result     : %s\n", passed[i] ? "PASS" : "FAIL");
    printf("===================================================\n");
}

/* roll number ke hisaab se index array ko insertion sort se sort karna */
void sortIndexByRoll(int idx[]) {
    int i, j, key;
    for (i = 0; i < n; i++) idx[i] = i;

    for (i = 1; i < n; i++) {
        key = idx[i];
        j = i - 1;
        while (j >= 0 && roll[idx[j]] > roll[key]) {
            idx[j + 1] = idx[j];
            j--;
        }
        idx[j + 1] = key;
    }
}

/* Binary search on sorted index array. Returns student index or -1 */
int binarySearchRoll(int idx[], int key) {
    int low = 0, high = n - 1, mid;
    while (low <= high) {
        mid = (low + high) / 2;
        if (roll[idx[mid]] == key) return idx[mid];
        else if (roll[idx[mid]] < key) low = mid + 1;
        else high = mid - 1;
    }
    return -1;
}

/* case-insensitive string compare (1 if equal) */
int sameName(char a[], char b[]) {
    int i = 0;
    while (a[i] && b[i]) {
        if (tolower(a[i]) != tolower(b[i])) return 0;
        i++;
    }
    return a[i] == b[i];
}

void searchModule() {
    int ch, r, i, pos, found = 0;
    int idx[MAX];
    char nm[30];

    if (n == 0) { printf("\nPehle data enter karo!\n"); return; }
    calculateResults();

    printf("\n1. Roll number se search (Binary Search)");
    printf("\n2. Name se search (Linear Search)");
    printf("\nChoice: ");
    scanf("%d", &ch);

    if (ch == 1) {
        printf("Roll No: ");
        scanf("%d", &r);
        sortIndexByRoll(idx);
        pos = binarySearchRoll(idx, r);
        if (pos == -1) printf("Roll number %d nahi mila.\n", r);
        else printMarksheet(pos);
    }
    else if (ch == 2) {
        printf("Name: ");
        scanf(" %29[^\n]", nm);
        for (i = 0; i < n; i++) {
            if (sameName(name[i], nm)) {
                printMarksheet(i);
                found = 1;
            }
        }
        if (!found) printf("'%s' naam ka koi student nahi mila.\n", nm);
    }
    else printf("Invalid choice!\n");
}


/* ------------------------------------------------------------
   MODULE 4 : ANALYSIS AND RANKING
   ------------------------------------------------------------ */

/* Bubble sort (descending by total) on index array */
void rankStudents() {
    int idx[MAX], i, j, temp;

    if (n == 0) { printf("\nPehle data enter karo!\n"); return; }
    calculateResults();

    for (i = 0; i < n; i++) idx[i] = i;

    for (i = 0; i < n - 1; i++) {
        for (j = 0; j < n - i - 1; j++) {
            if (total[idx[j]] < total[idx[j + 1]]) {
                temp = idx[j];
                idx[j] = idx[j + 1];
                idx[j + 1] = temp;
            }
        }
    }

    printf("\n================= RANK LIST =================\n");
    printf("%-5s %-6s %-20s %6s %8s\n", "Rank", "Roll", "Name", "Total", "Percent");
    printf("---------------------------------------------\n");

    int rank = 1;
    for (i = 0; i < n; i++) {
        /* same total = same rank */
        if (i > 0 && total[idx[i]] != total[idx[i - 1]])
            rank = i + 1;
        printf("%-5d %-6d %-20s %6d %7.2f%%\n",
               rank, roll[idx[i]], name[idx[i]], total[idx[i]], perc[idx[i]]);
    }
    printf("\nOverall Topper: %s (Roll %d) - %d marks\n",
           name[idx[0]], roll[idx[0]], total[idx[0]]);
}

void subjectAnalysis() {
    int i, j, high, low, hi_i, lo_i, passCount;
    float sum;

    if (n == 0) { printf("\nPehle data enter karo!\n"); return; }
    calculateResults();

    printf("\n============ SUBJECT-WISE ANALYSIS ============\n");
    for (j = 0; j < SUB; j++) {
        high = low = marks[0][j];
        hi_i = lo_i = 0;
        sum = 0;
        passCount = 0;

        for (i = 0; i < n; i++) {
            sum += marks[i][j];
            if (marks[i][j] > high) { high = marks[i][j]; hi_i = i; }
            if (marks[i][j] < low)  { low = marks[i][j];  lo_i = i; }
            if (marks[i][j] >= PASS_MARKS) passCount++;
        }

        printf("\n%s\n", subjects[j]);
        printf("  Highest  : %d (%s)\n", high, name[hi_i]);
        printf("  Lowest   : %d (%s)\n", low, name[lo_i]);
        printf("  Average  : %.2f\n", sum / n);
        printf("  Pass %%   : %.2f%%\n", (passCount * 100.0) / n);
    }
}

void overallPassPercentage() {
    int i, p = 0;
    if (n == 0) { printf("\nPehle data enter karo!\n"); return; }
    calculateResults();

    for (i = 0; i < n; i++)
        if (passed[i]) p++;

    printf("\nTotal Students : %d", n);
    printf("\nPassed         : %d", p);
    printf("\nFailed         : %d", n - p);
    printf("\nPass Percentage: %.2f%%\n", (p * 100.0) / n);
}

void analysisMenu() {
    int ch;
    do {
        printf("\n---- Analysis & Ranking ----");
        printf("\n1. Rank list (sorted by total)");
        printf("\n2. Subject-wise topper / highest / lowest / average");
        printf("\n3. Overall pass percentage");
        printf("\n0. Back");
        printf("\nChoice: ");
        scanf("%d", &ch);

        switch (ch) {
            case 1: rankStudents(); break;
            case 2: subjectAnalysis(); break;
            case 3: overallPassPercentage(); break;
            case 0: break;
            default: printf("Invalid choice!\n");
        }
    } while (ch != 0);
}


/* ------------------------------------------------------------
   MAIN
   ------------------------------------------------------------ */

int main() {
    int choice;

    do {
        printf("\n=====================================");
        printf("\n  ONLINE EXAMINATION RESULT ANALYZER");
        printf("\n=====================================");
        printf("\n1. Result Data Entry");
        printf("\n2. Show All Results (Calculation)");
        printf("\n3. Search Result");
        printf("\n4. Analysis & Ranking");
        printf("\n0. Exit");
        printf("\nEnter choice: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1: dataEntry(); break;
            case 2: showAllResults(); break;
            case 3: searchModule(); break;
            case 4: analysisMenu(); break;
            case 0: printf("\nThank you!\n"); break;
            default: printf("\nInvalid choice, dobara try karo.\n");
        }
    } while (choice != 0);

    return 0;
}
