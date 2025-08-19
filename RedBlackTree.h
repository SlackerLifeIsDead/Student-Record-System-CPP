#ifndef REDBLACKTREE_H
#define REDBLACKTREE_H

#include <fstream>
#include <iostream>
#include <queue>
#include <string>
#include <unordered_set>
#include <vector>

struct Student
{
    std::string name;
    std::string family;
    long long nationalID;
    int studentID;
    double gpa;
};

enum Color
{
    RED,
    BLACK
};

struct Node
{
    Student data;
    Node* parent;
    Node* left;
    Node* right;
    Color color;
};

class RedBlackTree
{
  private:
    Node* root;
    Node* minimum(Node* node);
    std::unordered_set<long long> nationalIDs;
    std::priority_queue<int, std::vector<int>, std::greater<int>> availableStudentIDs;
    int nextNewStudentID;

    void leftRotate(Node* x);
    void rightRotate(Node* x);
    void fixupInsert(Node* k);
    void findBestStudentsHelper(Node* node, double& maxGpa, std::vector<Student>& bestStudents);
    void findGEHelper(Node* node, double gpaThreshold, std::vector<Student>& results);
    void saveHelper(Node* node, std::ofstream& outFile);
    void findSuspendedHelper(Node* node, std::vector<int>& suspendedIDs);
    void transplant(Node* u, Node* v);
    void fixupDelete(Node* x);
    void getAllStudentsHelper(Node* node, std::vector<Student>& students);
    void destroyTree(Node* node);

  public:
    RedBlackTree();
    bool isNationalIDUnique(long long nationalID);
    void insert(const Student& student);
    Student* find(int studentID);
    int findSmallestAvailableStudentID();
    std::vector<Student> findBestGPAStudents();
    std::vector<Student> findGE(double gpaThreshold);
    std::vector<int> findSuspendedStudentIDs();
    bool changeStudentInfo(int studentID, const std::string& attribute, const std::string& newValue);
    void saveToFile(const std::string& filename);
    void loadFromFile(const std::string& filename);
    void deleteNode(int studentID);
    std::vector<Student> getAllStudents();
    bool isEmpty();
    ~RedBlackTree();
};

#endif