# Pakistani School Management System (C++ / Dev-C++)

A C++-only console school management program for a school of 1,000 students, with classes 1–10, sections A/B, boys' and girls' groups, monthly fee calculations in PKR, configurable discount categories, and marks-to-letter-grade calculations.

## Run in Dev-C++

1. Open `school_management.cpp`.
2. Select **Execute → Compile & Run** (or press **F11**).
3. Choose options from the console menu.

Use a Dev-C++ compiler configured for C++14 or newer. The program uses only the C++ standard library and saves its files beside the running program.

## Included sample data

- One hundred Pakistani student demo records (50 boys and 50 girls) with Pakistani names, classes, sections, fee discounts, marks, and letter grades. These are sample records, not a complete list of 1,000 students.
- Fifty sample staff: one principal, 24 other male staff, and 25 female staff.
- The included `students.txt` contains all 100 sample records; missing student/staff files are generated automatically, and changes persist between runs.
- If upgrading from the previous 10-student sample, the program recognizes that original sample list and appends 90 records without replacing the existing ten.

## Fee and grading examples

- Classes 1–8 use example monthly fees from PKR 5,000 to PKR 8,500.
- Classes 9 and 10 use PKR 10,000 monthly, as requested.
- Demo discount categories: None (0%), Sibling (10%), Merit (20%). Discounts reduce the calculated monthly fee.
- Grades are calculated from marks: A+ (90–100), A (80–89), B (70–79), C (60–69), D (50–59), F (below 50).

Fee tiers and discount percentages are illustrative settings in the source; confirm and change them to match the school's actual policy before use. This project is a learning/demo application, not production software for real student data.
