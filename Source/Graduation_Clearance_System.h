
#ifndef GRADUATION_CLEARANCE_SYSTEM_H
#define GRADUATION_CLEARANCE_SYSTEM_H

#include <iostream>
#include <string>
#include <limits>
#include <cstdlib>
#include <ctime>

using namespace std;

const int MAX = 50;
const int RequiredHours = 140;

// Queue
extern int requests[MAX];
extern int finishedSteps[MAX];
extern int front;
extern int rear;
extern int queueCount;

// Stack
extern string CompletedSteps[MAX];
extern int CompletedStudentIDs[MAX];
extern int top;

// BST
struct StudentNode {
    int id;
    string name;
    string department;
    int CompletedHours;
    bool clearanceCompleted;
    StudentNode *left, *right;
};

extern StudentNode *root;

// Linked List
struct RequirementNode {
    string step;
    RequirementNode *next;
};

extern RequirementNode *csHead;
extern RequirementNode *accountingHead;

// Function declarations

void show();
int readInt(string message);

void AddRequirement(RequirementNode *&head, const string &step);
void SetupRequirements();
RequirementNode *GetRequirements(const string &department);
void DisplayDepartmentRequirements(const string &department);
void DeleteRequirements(RequirementNode *&head);

StudentNode *SearchStudent(StudentNode *root, int id);
StudentNode *InsertStudent(StudentNode *root, int id, string name, string department);
void DisplayStudents(StudentNode *root, int &count);

bool HasPendingRequest(int id);
bool HasPartiallyProcessedRequest(int id);

string ChooseDepartment();

void AddNewStudent();
void DisplayAllStudents();
void SearchByID();
void CheckCreditHours();
void AddClearance();
void AddClearanceProcessNextClearance();
void ViewCompletedClearanceSteps();
void UndoLastClearanceStep();

StudentNode *FindMin(StudentNode *root);
StudentNode *deleteStudent(StudentNode *root, int id);

void DeleteStudent();
void UpdateStudentInformation();
void DeleteStudentTree(StudentNode *root);

#endif

