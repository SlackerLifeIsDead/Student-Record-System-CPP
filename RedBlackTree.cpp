#include "RedBlackTree.h"
#include <sstream>

using namespace std;

RedBlackTree::RedBlackTree() : root(nullptr)
{
    nextNewStudentID = 1000001;
}

bool RedBlackTree::isNationalIDUnique(long long nationalID)
{
    return nationalIDs.find(nationalID) == nationalIDs.end();
}

void RedBlackTree::insert(const Student& student)
{
    nationalIDs.insert(student.nationalID);
    Node* newNode = new Node;
    newNode->data = student;
    newNode->parent = nullptr;
    newNode->left = nullptr;
    newNode->right = nullptr;
    newNode->color = RED;

    Node* y = nullptr;
    Node* x = this->root;

    while (x != nullptr)
    {
        y = x;
        if (newNode->data.studentID < x->data.studentID)
        {
            x = x->left;
        }
        else
        {
            x = x->right;
        }
    }

    newNode->parent = y;
    if (y == nullptr)
    {
        root = newNode;
    }
    else if (newNode->data.studentID < y->data.studentID)
    {
        y->left = newNode;
    }
    else
    {
        y->right = newNode;
    }

    fixupInsert(newNode);
}

Student* RedBlackTree::find(int studentID)
{
    Node* currentNode = root;
    while (currentNode != nullptr)
    {
        if (studentID == currentNode->data.studentID)
        {
            return &(currentNode->data);
        }

        if (studentID < currentNode->data.studentID)
        {
            currentNode = currentNode->left;
        }
        else
        {
            currentNode = currentNode->right;
        }
    }
    return nullptr;
}

int RedBlackTree::findSmallestAvailableStudentID()
{
    if (!availableStudentIDs.empty())
    {
        int smallestID = availableStudentIDs.top();
        availableStudentIDs.pop();
        return smallestID;
    }
    else
    {
        int newID = nextNewStudentID;
        nextNewStudentID++;
        return newID;
    }
}

vector<Student> RedBlackTree::findBestGPAStudents()
{
    if (isEmpty())
    {
        return {};
    }

    vector<Student> bestStudents;
    double maxGpa = 0.0;
    findBestStudentsHelper(this->root, maxGpa, bestStudents);
    return bestStudents;
}

vector<Student> RedBlackTree::findGE(double gpaThreshold)
{
    vector<Student> results;
    findGEHelper(this->root, gpaThreshold, results);
    return results;
}

vector<int> RedBlackTree::findSuspendedStudentIDs()
{
    vector<int> suspendedIDs;
    findSuspendedHelper(this->root, suspendedIDs);
    return suspendedIDs;
}

bool RedBlackTree::changeStudentInfo(int studentID, const string& attribute, const string& newValue)
{
    Student* studentToChange = find(studentID);
    if (studentToChange == nullptr)
    {
        return false;
    }

    string upperAttr = attribute;
    for (char& c : upperAttr)
    {
        c = toupper(c);
    }

    if (upperAttr == "NAME")
    {
        studentToChange->name = newValue;
    }
    else if (upperAttr == "FAMILY")
    {
        studentToChange->family = newValue;
    }
    else if (upperAttr == "GPA")
    {
        studentToChange->gpa = stod(newValue);
    }
    else if (upperAttr == "ID")
    {
        long long newNationalID = stoll(newValue);
        if (!isNationalIDUnique(newNationalID))
        {
            return false;
        }
        nationalIDs.erase(studentToChange->nationalID);
        nationalIDs.insert(newNationalID);
        studentToChange->nationalID = newNationalID;
    }
    else
    {
        return false;
    }
    return true;
}

void RedBlackTree::saveToFile(const string& filename)
{
    ofstream outFile(filename);
    if (!outFile.is_open())
    {
        cout << "Error: Could not open file to save." << endl;
        return;
    }
    saveHelper(this->root, outFile);
    outFile.close();
}

void RedBlackTree::loadFromFile(const string& filename)
{
    ifstream inFile(filename);
    if (!inFile.is_open())
    {
        cout << "No existing database file found. Starting fresh." << endl;
        return;
    }

    string line;
    int maxID = 0;
    std::unordered_set<int> loadedIDs;

    while (getline(inFile, line))
    {
        stringstream ss(line);
        string part;
        Student s;

        getline(ss, s.name, ',');
        getline(ss, s.family, ',');
        getline(ss, part, ',');
        s.nationalID = stoll(part);
        getline(ss, part, ',');
        s.studentID = stoi(part);
        getline(ss, part, ',');
        s.gpa = stod(part);

        this->insert(s);
        loadedIDs.insert(s.studentID);

        if (s.studentID > maxID)
        {
            maxID = s.studentID;
        }
    }
    inFile.close();

    this->nextNewStudentID = maxID + 1;

    for (int id = 1000001; id < maxID; ++id)
    {
        if (loadedIDs.find(id) == loadedIDs.end())
        {
            this->availableStudentIDs.push(id);
        }
    }
}

void RedBlackTree::deleteNode(int studentID)
{
    Node* z = root;
    Node *x, *y;

    while (z != nullptr && z->data.studentID != studentID)
    {
        if (z->data.studentID < studentID)
        {
            z = z->right;
        }
        else
        {
            z = z->left;
        }
    }

    if (z == nullptr)
    {
        cout << "Student with ID " << studentID << " not found." << endl;
        return;
    }

    nationalIDs.erase(z->data.nationalID);
    availableStudentIDs.push(z->data.studentID);

    y = z;
    Color y_original_color = y->color;

    if (z->left == nullptr)
    {
        x = z->right;
        transplant(z, z->right);
    }
    else if (z->right == nullptr)
    {
        x = z->left;
        transplant(z, z->left);
    }
    else
    {
        y = minimum(z->right);
        y_original_color = y->color;
        x = y->right;
        if (y->parent == z)
        {
            if (x != nullptr)
            {
                x->parent = y;
            }
        }
        else
        {
            transplant(y, y->right);
            y->right = z->right;
            y->right->parent = y;
        }
        transplant(z, y);
        y->left = z->left;
        y->left->parent = y;
        y->color = z->color;
    }

    delete z;

    if (y_original_color == BLACK)
    {
        if (x != nullptr)
        {
            fixupDelete(x);
        }
    }
}

vector<Student> RedBlackTree::getAllStudents()
{
    vector<Student> students;
    getAllStudentsHelper(root, students);
    return students;
}

bool RedBlackTree::isEmpty()
{
    return root == nullptr;
}

void RedBlackTree::leftRotate(Node* x)
{
    Node* y = x->right;
    x->right = y->left;
    if (y->left != nullptr)
    {
        y->left->parent = x;
    }

    y->parent = x->parent;
    if (x->parent == nullptr)
    {
        this->root = y;
    }
    else if (x == x->parent->left)
    {
        x->parent->left = y;
    }
    else
    {
        x->parent->right = y;
    }
    y->left = x;
    x->parent = y;
}

void RedBlackTree::rightRotate(Node* x)
{
    Node* y = x->left;
    x->left = y->right;
    if (y->right != nullptr)
    {
        y->right->parent = x;
    }

    y->parent = x->parent;

    if (x->parent == nullptr)
    {
        this->root = y;
    }
    else if (x == x->parent->right)
    {
        x->parent->right = y;
    }
    else
    {
        x->parent->left = y;
    }
    y->right = x;
    x->parent = y;
}

void RedBlackTree::fixupInsert(Node* k)
{
    Node* u;
    while (k->parent != nullptr && k->parent->color == RED)
    {
        if (k->parent == k->parent->parent->right)
        {
            u = k->parent->parent->left;
            if (u != nullptr && u->color == RED)
            {
                u->color = BLACK;
                k->parent->color = BLACK;
                k->parent->parent->color = RED;
                k = k->parent->parent;
            }
            else
            {
                if (k == k->parent->left)
                {
                    k = k->parent;
                    rightRotate(k);
                }

                k->parent->color = BLACK;
                k->parent->parent->color = RED;
                leftRotate(k->parent->parent);
            }
        }
        else
        {
            u = k->parent->parent->right;
            if (u != nullptr && u->color == RED)
            {
                u->color = BLACK;
                k->parent->color = BLACK;
                k->parent->parent->color = RED;
                k = k->parent->parent;
            }
            else
            {
                if (k == k->parent->right)
                {
                    k = k->parent;
                    leftRotate(k);
                }

                k->parent->color = BLACK;
                k->parent->parent->color = RED;
                rightRotate(k->parent->parent);
            }
        }
        if (k == root)
        {
            break;
        }
    }
    root->color = BLACK;
}

void RedBlackTree::findBestStudentsHelper(Node* node, double& maxGpa, vector<Student>& bestStudents)
{
    if (node == nullptr)
    {
        return;
    }

    if (node->data.gpa > maxGpa)
    {
        maxGpa = node->data.gpa;
        bestStudents.clear();
        bestStudents.push_back(node->data);
    }
    else if (node->data.gpa == maxGpa)
    {

        bestStudents.push_back(node->data);
    }

    findBestStudentsHelper(node->left, maxGpa, bestStudents);
    findBestStudentsHelper(node->right, maxGpa, bestStudents);
}

void RedBlackTree::findGEHelper(Node* node, double gpaThreshold, vector<Student>& results)
{
    if (node == nullptr)
    {
        return;
    }

    findGEHelper(node->left, gpaThreshold, results);

    if (node->data.gpa >= gpaThreshold)
    {
        results.push_back(node->data);
    }

    findGEHelper(node->right, gpaThreshold, results);
}

void RedBlackTree::saveHelper(Node* node, ofstream& outFile)
{
    if (node == nullptr)
    {
        return;
    }

    saveHelper(node->left, outFile);
    outFile << node->data.name << "," << node->data.family << "," << node->data.nationalID << "," << node->data.studentID << "," << node->data.gpa << "\n";
    saveHelper(node->right, outFile);
}

void RedBlackTree::findSuspendedHelper(Node* node, vector<int>& suspendedIDs)
{
    if (node == nullptr)
    {
        return;
    }

    findSuspendedHelper(node->left, suspendedIDs);

    if (node->data.gpa <= 12.0)
    {
        suspendedIDs.push_back(node->data.studentID);
    }
    findSuspendedHelper(node->right, suspendedIDs);
}

Node* RedBlackTree::minimum(Node* node)
{
    while (node->left != nullptr)
    {
        node = node->left;
    }
    return node;
}

void RedBlackTree::transplant(Node* u, Node* v)
{
    if (u->parent == nullptr)
    {
        root = v;
    }
    else if (u == u->parent->left)
    {
        u->parent->left = v;
    }
    else
    {
        u->parent->right = v;
    }

    if (v != nullptr)
    {
        v->parent = u->parent;
    }
}

void RedBlackTree::fixupDelete(Node* x)
{
    Node* s;
    while (x != root && (x == nullptr || x->color == BLACK))
    {
        if (x == x->parent->left)
        {
            s = x->parent->right;
            if (s->color == RED)
            {
                s->color = BLACK;
                x->parent->color = RED;
                leftRotate(x->parent);
                s = x->parent->right;
            }

            if ((s->left == nullptr || s->left->color == BLACK) && (s->right == nullptr || s->right->color == BLACK))
            {
                s->color = RED;
                x = x->parent;
            }
            else
            {
                if (s->right == nullptr || s->right->color == BLACK)
                {
                    if (s->left != nullptr)
                    {
                        s->left->color = BLACK;
                    }

                    s->color = RED;
                    rightRotate(s);
                    s = x->parent->right;
                }

                s->color = x->parent->color;
                x->parent->color = BLACK;

                if (s->right != nullptr)
                {
                    s->right->color = BLACK;
                }

                leftRotate(x->parent);
                x = root;
            }
        }
        else
        {
            s = x->parent->left;
            if (s->color == RED)
            {
                s->color = BLACK;
                x->parent->color = RED;
                rightRotate(x->parent);
                s = x->parent->left;
            }

            if ((s->right == nullptr || s->right->color == BLACK) && (s->left == nullptr || s->left->color == BLACK))
            {
                s->color = RED;
                x = x->parent;
            }
            else
            {
                if (s->left == nullptr || s->left->color == BLACK)
                {
                    if (s->right != nullptr)
                    {
                        s->right->color = BLACK;
                    }

                    s->color = RED;
                    leftRotate(s);
                    s = x->parent->left;
                }
                s->color = x->parent->color;
                x->parent->color = BLACK;

                if (s->left != nullptr)
                {
                    s->left->color = BLACK;
                }

                rightRotate(x->parent);
                x = root;
            }
        }
    }

    if (x != nullptr)
    {
        x->color = BLACK;
    }
}

void RedBlackTree::getAllStudentsHelper(Node* node, vector<Student>& students)
{
    if (node == nullptr)
    {
        return;
    }

    getAllStudentsHelper(node->left, students);
    students.push_back(node->data);
    getAllStudentsHelper(node->right, students);
}

void RedBlackTree::destroyTree(Node* node)
{
    if (node != nullptr)
    {
        destroyTree(node->left);
        destroyTree(node->right);
        delete node;
    }
}

RedBlackTree::~RedBlackTree()
{
    destroyTree(this->root);
}