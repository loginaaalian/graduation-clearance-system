#include <cstdlib>
#include <ctime>
#include <iostream>
#include <limits>
#include <string>
using namespace std;

const int MAX = 50;
const int RequiredHours = 140;

// Queue
int requests[MAX];
int finishedSteps[MAX];
int front = 0;
int rear = -1;
int queueCount = 0;

// Stack
string CompletedSteps[MAX];
int CompletedStudentIDs[MAX];
int top = -1;
    
// BST
struct StudentNode {
    int id ;
    string name ;
    string department ;
    int CompletedHours ;
    bool clearanceCompleted ;
    StudentNode* left, * right ;
};

StudentNode* root = nullptr;
// BST Search
StudentNode* SearchStudent(StudentNode* root, int id) {
    if (root == nullptr) {
        return nullptr;
    }

    if (id == root->id) {
        return root;
    }

    if (id < root->id) {
        return SearchStudent(root->left, id);
    }
    else {
        return SearchStudent(root->right, id);
    }
}

// BST Insert
StudentNode* InsertStudent(StudentNode* root, int id, string name,
    string department) {

    if (root == nullptr) {
        StudentNode* NewNode = new StudentNode;

        NewNode->id = id;
        NewNode->name = name;
        NewNode->department = department;
        NewNode->CompletedHours = 0;
        NewNode->clearanceCompleted = false;
        NewNode->left = nullptr;
        NewNode->right = nullptr;

        return NewNode;
    }

    if (id < root->id) {
        root->left = InsertStudent(root->left, id, name, department);
    }
    else if (id > root->id) {
        root->right = InsertStudent(root->right, id, name, department);
    }
    else {
        cout << "Student ID already exists\n";
    }

    return root;
}

// Linked List
struct RequirementNode {
    string step;
    RequirementNode* next;
};

RequirementNode* csHead = nullptr;
RequirementNode* accountingHead = nullptr;
// Linked List functions
void AddRequirement(RequirementNode*& head, const string& step) {
    RequirementNode* NewNode = new RequirementNode{ step, nullptr };

    if (head == nullptr) {
        head = NewNode;
        return;
    }

    RequirementNode* current = head;

    while (current->next != nullptr) {
        current = current->next;
    }

    current->next = NewNode;
}

void SetupRequirements() {
    AddRequirement(csHead, "Library Clearance");
    AddRequirement(csHead, "Computer Lab Clearance");
    AddRequirement(csHead, "Finance Clearance");

    AddRequirement(accountingHead, "Library Clearance");
    AddRequirement(accountingHead, "Department Office Clearance");
    AddRequirement(accountingHead, "Finance Clearance");
}

RequirementNode* GetRequirements(const string& department) {
    if (department == "CS") {
        return csHead;
    }

    if (department == "Accounting") {
        return accountingHead;
    }

    return nullptr;
}

void DisplayDepartmentRequirements(const string& department) {
    RequirementNode* current = GetRequirements(department);

    if (current == nullptr) {
        cout << "\nNo requirements found \n";
        return;
    }

    cout << "\nRequirements for " << department << ":\n";

    int number = 1;

    while (current != nullptr) {
        cout << number << ". " << current->step << endl;
        current = current->next;
        number++;
    }
}

void DeleteRequirements(RequirementNode*& head) {
    while (head != nullptr) {
        RequirementNode* nextNode = head->next;
        delete head;
        head = nextNode;
    }
}
// Menu
void show() {
    cout << "\n";
    cout << "==================================================\n";
    cout << "             GRADUATION CLEARANCE SYSTEM          \n";
    cout << "==================================================\n";
    cout << "                                                  \n";
    cout << "   [1]  Add New Student                           \n";
    cout << "   [2]  Display All Students                      \n";
    cout << "   [3]  Search Student By ID                      \n";
    cout << "   [4]  Add Clearance Request                     \n";
    cout << "   [5]  Process Next Clearance Request            \n";
    cout << "   [6]  View Completed Clearance Steps            \n";
    cout << "   [7]  Delete Student                            \n";
    cout << "   [8]  Update Student Information                \n";
    cout << "   [9]  Check Credit Hours                        \n";
    cout << "   [10] Undo Last Clearance Step                 \n";
    cout << "   [11] Exit                                      \n";
    cout << "                                                  \n";
    cout << "--------------------------------------------------\n";
    cout << "   Select an option: ";
}

// Input Validation
int readInt(string message) {
    int number;

    cout <<message;

    while (!(cin >> number)) {
        cout << "Invalid input Please enter a number: ";
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(),'\n');
    }

    return number;
}


// Check Pending Requests
bool HasPendingRequest(int id) {
    for (int i = 0; i < queueCount; i++) {
        int index = (front + i) % MAX;

        if (requests[index] == id) {
            return true;
        }
    }

    return false;
}

// Check Partially Processed Requests
bool HasPartiallyProcessedRequest(int id) {
    for (int i = 0; i < queueCount; i++) {
        int index = (front + i) % MAX;

        if (requests[index] == id && finishedSteps[index] > 0) {
            return true;
        }
    }

    return false;
}

// ChooseDepartment
string ChooseDepartment() {
    int choice;

    while (true) {
        cout << "\nChoose Department\n";
        cout << "1. Computer Science (CS)\n";
        cout << "2. Accounting\n";

        choice = readInt("Enter your choice: ");

        if (choice == 1) {
            return "CS";
        }
        else if (choice == 2) {
            return "Accounting";
        }
        else {
            cout << "\nInvalid Choice \n choose 1 or 2\n";
        }
    }
}

// AddStudent
void AddNewStudent() {
    string name;
    string department;

    cout << "Enter your name:";
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
    getline(cin, name);

    department=ChooseDepartment();

    int id;

    do {
        id = 1000 + rand() % 9000;
    } while (SearchStudent(root, id) != nullptr);

    root = InsertStudent(root, id, name, department);

    cout << "\nStudent added successfully\n";
    cout << "Student ID: " << id << endl;
}

// Display Students Inorder
void DisplayStudents(StudentNode* root, int& count) {
    if (root == nullptr) {
        return;
    }

    DisplayStudents(root->left, count);

    cout << "\nStudent"<< count << endl;
    cout << "Name:"<< root->name << endl;
    cout << "ID:"<< root->id << endl;
    cout << "Department:"<< root->department << endl;
    cout << "Completed Hours:"<< root->CompletedHours << endl;
    cout << "Required Hours:"<< RequiredHours << endl;

    cout << "Clearance Status:";

    if (root->clearanceCompleted) {
        cout << "Completed\n";
    }
    else {
        cout << "Not Completed\n";
    }

    count++;

    DisplayStudents(root->right, count);
}

void DisplayAllStudents() {
    if (root == nullptr) {
        cout << "No Students Found\n";
        return;
    }

    int count = 1;
    DisplayStudents(root, count);
}

// SearchStudent
void SearchByID() {
    int id = readInt("Enter Student ID:");

    StudentNode* result = SearchStudent(root, id);

    if (result == nullptr) {
        cout << "\nStudent not found\n";
    }
    else {
        cout << "\nStudent found successfully\n";
        cout << "Name: " << result->name << endl;
        cout << "ID: " << result->id << endl;
        cout << "Department: " << result->department << endl;
        cout << "Completed Hours: " << result->CompletedHours << endl;
        cout << "Required Hours: " << RequiredHours << endl;

        cout << "Clearance Status:";

        if (result->clearanceCompleted) {
            cout << "Completed\n";
        }
        else {
            cout << "Not completed\n";
        }

        DisplayDepartmentRequirements(result->department);
    }
}

// Check CreditHours
void CheckCreditHours() {
    int id = readInt("Enter Student ID:");

    StudentNode* student = SearchStudent(root, id);

    if (student == nullptr) {
        cout << "\nStudent not found\n";
        return;
    }

    int hours = readInt(" Enter completed credit hours ");

    if (hours < 0) {
        cout << "\nInvalid hours\n";
        return;
    }

    student->CompletedHours = hours;

    cout << "\nCompleted Hours: " << student->CompletedHours << endl;
    cout << "Required Hours: " << RequiredHours << endl;

    if (hours >= RequiredHours) {
        cout << "\nStudent has completed the required credit hours\n";
        cout << "Eligible for graduation clearance.\n";
    }
    else {
        cout << "\nStudent has not completed the required credit hours\n";
        cout << "Remaining Hours:" << RequiredHours - hours << endl;
    }
}

// AddClearanceRequest
void AddClearance() {
    int id = readInt("Enter Student ID:");

    StudentNode* student = SearchStudent(root, id);

    if (student == nullptr) {
        cout << "Student not found\n";
        return;
    }

    if (student->CompletedHours < RequiredHours) {
        cout << "\nCannot add clearance request\n";
        cout << "Student has not completed the required credit hours\n";
        cout << "Completed Hours  " << student->CompletedHours << endl;
        cout << "Required Hours " << RequiredHours << endl;
        cout << "Remaining Hours " << RequiredHours - student->CompletedHours
            << endl;
        return;
    }

    if (student->clearanceCompleted) {
        cout << "\nThis student's clearance is already completed.\n";
        return;
    }

    if (HasPendingRequest(id)) {
        cout << "\nThis student already has a pending request.\n";
        return;
    }

    if (queueCount == MAX) {
        cout << "Clearance Queue is full\n";
        return;
    }

    rear = (rear + 1) % MAX;
    requests[rear] = id;
    finishedSteps[rear] = 0;
    queueCount++;

    cout << "\nClearance request added successfully\n";
    cout << "Student Name: " << student->name << endl;
    cout << "Student ID:" << student->id << endl;
}

// ProcessNextClearanceRequest
void AddClearanceProcessNextClearance() {
    if (queueCount == 0) {
        cout << "\nNo Clearance requests found\n";
        return;
    }

    int id = requests[front];

    StudentNode* student = SearchStudent(root, id);

    if (student == nullptr) {
        cout << "\nStudent not found\n";

        front = (front + 1) % MAX;
        queueCount--;

        return;
    }

    RequirementNode* step = GetRequirements(student->department);

    if (step == nullptr) {
        cout << "\nNo requirements found for this department.\n";
        cout << "Request is still pending.\n";
        return;
    }

    cout << "\nProcessing clearance request\n";
    cout << "Student Name: " << student->name << endl;
    cout << "Student ID: " << student->id << endl;

    for (int i = 0; i < finishedSteps[front]; i++) {
        if (step != nullptr) {
            step = step->next;
        }
    }

    while (step != nullptr) {
        if (top == MAX - 1) {
            cout << "\nCompleted clearance stack is full\n";
            cout << "Request is still pending.\n";
            return;
        }

        string answer;

        cout << step->step << "completed? Y/N:";

        if (!(cin >> answer)) {
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            cout << "Invalid input. Request is still pending.\n";
            return;
        }

        if (answer == "N" || answer == "n") {
            cout << "Request is still pending.\n";
            return;
        }

        if (answer != "Y" && answer != "y") {
            cout << "Please enter Y or N\n";
            continue;
        }

        top++;
        CompletedSteps[top] = "Student " + to_string(id) + " - " + step->step;
        CompletedStudentIDs[top] = id;

        finishedSteps[front]++;

        step = step->next;
    }

    student->clearanceCompleted = true;

    front = (front + 1) % MAX;
    queueCount--;

    cout << "\nClearance Request Processed Successfully\n";
    cout << "Student Clearance Completed!\n";
}

// ViewCompletedSteps
void ViewCompletedClearanceSteps() {
    if (top == -1) {
        cout << "\nNo Completed clearance steps found\n";
        return;
    }

    cout << "\nCompleted clearance steps:\n";

    for (int i = top; i >= 0; i--) {
        cout << CompletedSteps[i] << endl;
    }
}

// Undo Last Clearance Step
void UndoLastClearanceStep() {
    if (top == -1) {
        cout << "\nThere is no completed step to undo.\n";
        return;
    }

    int id = CompletedStudentIDs[top];
    StudentNode* student = SearchStudent(root, id);

    if (student == nullptr) {
        cout << "\nThe student no longer exists. Cannot undo this step.\n";
        return;
    }

    int requestIndex = -1;

    // Check if the student's request still in the queue.
    for (int i = 0; i < queueCount; i++) {
        int index = (front + i) % MAX;

        if (requests[index] == id) {
            requestIndex = index;
            break;
        }
    }

    if (requestIndex != -1) {
        if (finishedSteps[requestIndex] == 0) {
            cout << "\nNo completed step found for this request.\n";
            return;
        }

        finishedSteps[requestIndex]--;
    }
    else {
        // If the clearance was fully completed  put the request back at the front
        if (!student->clearanceCompleted) {
            cout << "\nThis clearance step cannot be undone now.\n";
            return;
        }

        if (queueCount == MAX) {
            cout << "\nThe clearance queue is full. Cannot undo this step.\n";
            return;
        }

        RequirementNode* step = GetRequirements(student->department);
        int totalSteps = 0;

        while (step != nullptr) {
            totalSteps++;
            step = step->next;
        }

        if (totalSteps == 0) {
            cout << "\nNo clearance requirements found.\n";
            return;
        }

        front = (front - 1 + MAX) % MAX;
        requests[front] = id;
        finishedSteps[front] = totalSteps - 1;
        queueCount++;

        if (queueCount == 1) {
            rear = front;
        }

        student->clearanceCompleted = false;
    }

    cout << "\nUndo successful!\n";
    cout << "Last completed step has been reversed:\n";
    cout << CompletedSteps[top] << endl;

    top--;
}

// BST Delete
StudentNode* FindMin(StudentNode* root) {
    while (root->left != nullptr) {
        root = root->left;
    }

    return root;
}

StudentNode* deleteStudent(StudentNode* root, int id) {
    if (root == nullptr) {
        return nullptr;
    }

    if (id < root->id) {
        root->left = deleteStudent(root->left, id);
    }
    else if (id > root->id) {
        root->right = deleteStudent(root->right, id);
    }
    else {
        if (root->left == nullptr && root->right == nullptr) {
            delete root;
            return nullptr;
        }
        else if (root->left == nullptr) {
            StudentNode* temp = root->right;
            delete root;
            return temp;
        }
        else if (root->right == nullptr) {
            StudentNode* temp = root->left;
            delete root;
            return temp;
        }
        else {
            StudentNode* temp = FindMin(root->right);

            root->id = temp->id;
            root->name = temp->name;
            root->department = temp->department;
            root->CompletedHours = temp->CompletedHours;
            root->clearanceCompleted = temp->clearanceCompleted;

            root->right = deleteStudent(root->right, temp->id);
        }
    }

    return root;
}

// Delete Student
void DeleteStudent() {
    int id = readInt("Enter student ID to delete: ");

    if (SearchStudent(root, id) == nullptr) {
        cout << "\nStudent not found\n";
        return;
    }

    if (HasPendingRequest(id)) {
        cout << "\nCannot delete this student.\n";
        cout << "The student has a pending clearance request.\n";
        return;
    }

    root = deleteStudent(root, id);

    cout << "\nStudent Deleted Successfully\n";
}

// Update Student
void UpdateStudentInformation() {
    int id = readInt("Enter student ID: ");

    StudentNode* student = SearchStudent(root, id);

    if (student == nullptr) {
        cout << "\nStudent not found\n";
        return;
    }

    cout << "\nCurrent Name: " << student->name << endl;
    cout << "Current Department: " << student->department << endl;
    cout << "Completed Hours: " << student->CompletedHours << endl;

    bool partialRequest = HasPartiallyProcessedRequest(id);

    cout << "\nEnter New Name: ";
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
    getline(cin, student->name);

    if (partialRequest) {
        cout << "\nName updated successfully.\n";
        cout << "Department cannot be changed while a request is partially "
            "processed.\n";
        return;
    }

    cout << "\nChoose New Department:\n";
    string newDepartment = ChooseDepartment();

    student->department = newDepartment;
    student->clearanceCompleted = false;

    cout << "\nStudent Information updated successfully\n";
}

// Free BST memory
void DeleteStudentTree(StudentNode* root) {
    if (root == nullptr) {
        return;
    }

    DeleteStudentTree(root->left);
    DeleteStudentTree(root->right);

    delete root;
}

// Main
int main() {
    srand(time(NULL));

    SetupRequirements();

    int usernum = 0;

    while (usernum != 11) {
        show();

        usernum = readInt("");

        switch (usernum) {
        case 1:
            AddNewStudent();
            break;

        case 2:
            DisplayAllStudents();
            break;

        case 3:
            SearchByID();
            break;

        case 4:
            AddClearance();
            break;

        case 5:
            AddClearanceProcessNextClearance();
            break;

        case 6:
            ViewCompletedClearanceSteps();
            break;

        case 7:
            DeleteStudent();
            break;

        case 8:
            UpdateStudentInformation();
            break;

        case 9:
            CheckCreditHours();
            break;

        case 10:
            UndoLastClearanceStep();
            break;

        case 11:
            cout << "\nGood Luck\n";
            break;

        default:
            cout << "\nInvalid Choice\n";
            break;
        }
    }

    DeleteRequirements(csHead);
    DeleteRequirements(accountingHead);
    DeleteStudentTree(root);

    return 0;
}
