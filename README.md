 Graduation Clearance System

A C++ console-based application developed as a Data Structures course project (CS212) at Misr University for Science & Technology.

The system manages student graduation clearance requests by organizing student records, tracking department requirements, processing clearance requests, and supporting undo operations.

## Project Overview

The Graduation Clearance System helps manage the graduation clearance process through four integrated data structures. It checks student eligibility based on completed credit hours and tracks the completion of required clearance steps.

**Minimum Graduation Requirement:** 140 Credit Hours

Features

- Add new student records.
- Display registered students.
- Search for students by ID.
- Update student information.
- Delete student records.
- Check graduation eligibility.
- Submit clearance requests.
- Process clearance requests in FIFO order.
- Track completed clearance steps.
- Resume pending requests from the last unfinished step.
- Undo the last completed clearance step.
- View completed clearance steps.

_ Data Structures Used _

| Data Structure | Purpose |
|---|---|
| Binary Search Tree (BST) | Store, search, update, and manage student records. |
| Circular Queue | Manage clearance requests using FIFO. |
| Singly Linked List | Store department clearance requirements. |
| Stack | Track completed steps and support undo using LIFO. |

 _ Project Workflow _

1. Register a new student.
2. Enter the student's information and department.
3. Check whether the student has completed at least 140 credit hours.
4. Submit an eligible clearance request.
5. Process the request according to the department requirements.
6. Store completed steps in the stack.
7. Keep unfinished requests pending when necessary.
8. Resume pending requests or undo the last completed step.

_ Project Structure _

```text
graduation-clearance-system/
│
├── README.md
│
├── Source/
│   └── Graduation_Clearance_System.cpp
│
├── Documentation/
│   ├── Technical_Report.pdf
│   └── Technical_Report.docx
│
├── Tests/
│   └── Main_Test_Cases.xlsx
│
├── Screenshots/
│
└── Submission_Info/
```

_ Requirements _

- C++ compiler supporting C++17.
- A C++ development environment such as Visual Studio Code, Code::Blocks, or Visual Studio.

_ Setup and Compilation _

1. Clone or download this repository.
2. Open the project folder in your development environment.
3. Navigate to the `Source` folder.
4. Compile the source code using a C++17 compiler.

Using g++:

```bash
g++ -std=c++17 Graduation_Clearance_System.cpp -o GraduationClearance
```

## Run the Application

On Windows:

```bash
GraduationClearance.exe
```

On Linux or macOS:

```bash
./GraduationClearance
```

_ Testing _

The project includes a separate Excel workbook containing 13 functional test cases, including test inputs, expected results, actual results, and execution status.

See the `Tests` folder for the test workbook.

_ Documentation _

The technical report is available in the `Documentation` folder. It explains:

- Problem definition and project objectives.
- Data model and data structures.
- Algorithms and implementation.
- Application workflow.
- Time and space complexity analysis.
- Testing results.
- Project limitations and future improvements.

_ Team Information _

**University:** Misr University for Science & Technology  
**Course:** CS212 – Data Structures  
**Project:** Graduation Clearance System  
**Semester:** Fall 2026–2027  
**Practical Section:** 7175\7170

_ Notes _

- Student records are stored in memory during application execution.
- Queue and stack have fixed capacities.
- Department clearance requirements are predefined in the source code.

---

**Graduation Clearance System – CS212 Data Structures Project**
