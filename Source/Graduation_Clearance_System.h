
#ifndef GRADUATION_CLEARANCE_H
#define GRADUATION_CLEARANCE_H

#include <string>

// Constants
extern const int MAX;
extern const int RequiredHours;

// Queue
extern int requests[MAX];
extern int finishedSteps[MAX];
extern int front;
extern int rear;
extern int queueCount;

// Stack
extern std::string CompletedSteps[MAX];
extern int CompletedStudentIDs[MAX];
extern int top;

// BST
struct StudentNode {
    int id;
    std::string name;
    std::string department;
    int CompletedHours;
    bool clearanceCompleted;
    StudentNode* left;
    StudentNode* right;
};

extern StudentNode* root;

// Linked List
struct RequirementNode {
    std::string step;
    RequirementNode* next;
};

// Linked List Heads
extern RequirementNode* csHead;
extern RequirementNode* accountingHead;

// BST Functions
StudentNode* SearchStudent(StudentNode* root, int id);
StudentNode* InsertStudent(StudentNode* root, int id,
                           std::string name, std::string department);
StudentNode* FindMin(StudentNode* root);
StudentNode* deleteStudent(StudentNode* root, int id);
void DisplayStudents(StudentNode* root, int& count);
void DisplayAllStudents();
void DeleteStudentTree(StudentNode* root);

// Linked List Functions
void AddRequirement(RequirementNode*& head, const std::string& step);
void SetupRequirements();
RequirementNode* GetRequirements(const std::string& department);
void DisplayDepartmentRequirements(const std::string& department);
void DeleteRequirements(RequirementNode*& head);

// Menu and Input
void show();
int readInt(std::string message);
std::string ChooseDepartment();

// Student Management
void AddNewStudent();
void SearchByID();
void DeleteStudent();
void UpdateStudentInformation();
void CheckCreditHours();

// Queue Functions
bool HasPendingRequest(int id);
bool HasPartiallyProcessedRequest(int id);
void AddClearance();
void AddClearanceProcessNextClearance();

// Stack Functions
void ViewCompletedClearanceSteps();
void UndoLastClearanceStep();

#endif
