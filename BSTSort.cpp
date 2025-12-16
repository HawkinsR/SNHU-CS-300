//============================================================================
// Name        : ProjectTwo.cpp
// Author      : Richard Hawkins
// Version     : 1.0
// Description : Project Two - Course Planner using Binary Search Tree
//============================================================================

#include <iostream>
#include <fstream>
#include <string>
#include <vector>
#include <sstream>
#include <algorithm>

using namespace std;

// Define a course
struct Course {
    string courseNumber; // Unique identifier (e.g., CSCI300)
    string courseTitle;
    vector<string> prerequisites;

    Course() {
    }
};

// Internal structure for tree node
struct Node {
    Course course;
    Node* left;
    Node* right;

    // Default constructor
    Node() {
        left = nullptr;
        right = nullptr;
    }

    // Initialize with a course
    Node(Course aCourse) :
        Node() {
        course = aCourse;
    }
};

/**
 * Define a class containing data members and methods to
 * implement a binary search tree
 */
class BinarySearchTree {

private:
    Node* root;

    void addNode(Node* node, Course course);
    void inOrder(Node* node);
    void destroyTree(Node* node);

public:
    BinarySearchTree();
    virtual ~BinarySearchTree();
    void InOrder();
    void Insert(Course course);
    Course Search(string courseNumber);
};

/**
 * Default constructor
 */
BinarySearchTree::BinarySearchTree() {
    // Initialize root
    root = nullptr;
}

/**
 * Destructor
 */
BinarySearchTree::~BinarySearchTree() {
    // Recurse from root deleting every node
    destroyTree(root);
}

/**
 * Recursive delete helper
 */
void BinarySearchTree::destroyTree(Node* node) {
    if (node != nullptr) {
        destroyTree(node->left);
        destroyTree(node->right);
        delete node;
    }
}

/**
 * Traverse the tree in order
 */
void BinarySearchTree::InOrder() {
    // Call inOrder function passing root
    inOrder(root);
}

/**
 * Insert a course
 */
void BinarySearchTree::Insert(Course course) {
    // If root is null, create new node as root
    if (root == nullptr) {
        root = new Node(course);
    }
    else {
        // Otherwise, add node to the tree
        addNode(root, course);
    }
}

/**
 * Search for a course
 */
Course BinarySearchTree::Search(string courseNumber) {
    // Start searching from the root
    Node* current = root;

    while (current != nullptr) {
        // If match found, return the course
        if (current->course.courseNumber == courseNumber) {
            return current->course;
        }
        // If courseNumber is smaller, go left
        if (courseNumber < current->course.courseNumber) {
            current = current->left;
        }
        // If courseNumber is larger, go right
        else {
            current = current->right;
        }
    }

    // Return empty course if not found
    Course course;
    return course;
}

/**
 * Add a course to some node (recursive)
 *
 * @param node Current node in tree
 * @param course Course to be added
 */
void BinarySearchTree::addNode(Node* node, Course course) {
    // If new course number is smaller, go left
    if (course.courseNumber.compare(node->course.courseNumber) < 0) {
        // If left is null, insert here
        if (node->left == nullptr) {
            node->left = new Node(course);
        }
        else {
            // Recurse down left subtree
            addNode(node->left, course);
        }
    }
    // If new course number is larger, go right
    else {
        // If right is null, insert here
        if (node->right == nullptr) {
            node->right = new Node(course);
        }
        else {
            // Recurse down right subtree
            addNode(node->right, course);
        }
    }
}

/**
 * In-Order traversal to print alphanumerically
 */
void BinarySearchTree::inOrder(Node* node) {
    if (node != nullptr) {
        // Traverse left
        inOrder(node->left);

        // Print course info
        cout << node->course.courseNumber << ", " << node->course.courseTitle << endl;

        // Traverse right
        inOrder(node->right);
    }
}
 
/**
 * Load a file containing courses into the BST
 *
 * @param csvPath the path to the file to load
 * @param bst the binary search tree instance
 */
void loadCourses(string csvPath, BinarySearchTree* bst) {
    cout << "Loading file " << csvPath << "..." << endl;

    ifstream file(csvPath);
    if (!file.is_open()) {
        cout << "Error: File cannot be opened. Please check the path." << endl;
        return;
    }

    string line;
    while (getline(file, line)) {
        stringstream ss(line);
        string token;
        vector<string> tokens;

        // Split line by comma
        while (getline(ss, token, ',')) {
            // Remove carriage return '\r' if present (handles Windows file endings)
            token.erase(remove(token.begin(), token.end(), '\r'), token.end());
            tokens.push_back(token);
        }

        // Validate format: must have at least 2 tokens (Id, Title)
        if (tokens.size() < 2) {
            // Skip malformed lines or empty lines
            continue;
        }

        Course course;
        course.courseNumber = tokens[0];
        course.courseTitle = tokens[1];

        // Any remaining tokens are prerequisites
        for (size_t i = 2; i < tokens.size(); ++i) {
            // Validation: Skip empty tokens (handles trailing commas in CSV)
            if (!tokens[i].empty()) {
                course.prerequisites.push_back(tokens[i]);
            }
        }

        // Insert into BST
        bst->Insert(course);
    }

    file.close();
    cout << "File loaded." << endl;
}

/**
 * The one and only main() method
 */
int main(int argc, char* argv[]) {

    // Define the binary search tree
    BinarySearchTree* bst = new BinarySearchTree();

    string fileName;
    string courseKey;
    Course course;
    int choice = 0;

    cout << "Welcome to the Course Planner." << endl;

    while (choice != 9) {
        cout << "\n  1. Load Data Structure." << endl;
        cout << "  2. Print Course List." << endl;
        cout << "  3. Print Course." << endl;
        cout << "  9. Exit" << endl;
        cout << "\nWhat would you like to do? ";

        // Input validation for integer choice
        if (!(cin >> choice)) {
            cout << "Invalid input. Please enter a number." << endl;
            cin.clear();
            cin.ignore(10000, '\n');
            continue;
        }
        // Consume the newline character so getline works correctly
        cin.ignore();

        switch (choice) {

        case 1:
            cout << "Enter the file name to load: ";
            getline(cin, fileName); // Using getline to handle spaces in filenames
            loadCourses(fileName, bst);
            break;

        case 2:
            cout << "CS Course List:" << endl;
            bst->InOrder();
            break;

        case 3:
            cout << "What course do you want to know about? ";
            cin >> courseKey;

            // Convert input to uppercase for case-insensitive search
            // transform(courseKey.begin(), courseKey.end(), courseKey.begin(), ::toupper);

            course = bst->Search(courseKey);

            if (!course.courseNumber.empty()) {
                cout << course.courseNumber << ", " << course.courseTitle << endl;
                cout << "Prerequisites: ";
                if (course.prerequisites.empty()) {
                    cout << "None" << endl;
                }
                else {
                    for (size_t i = 0; i < course.prerequisites.size(); ++i) {
                        cout << course.prerequisites[i];
                        if (i < course.prerequisites.size() - 1) {
                            cout << ", ";
                        }
                    }
                    cout << endl;
                }
            }
            else {
                cout << "Course " << courseKey << " not found." << endl;
            }
            break;

        case 9:
            cout << "Good bye." << endl;
            break;

        default:
            cout << choice << " is not a valid option." << endl;
            break;
        }
    }

    delete bst;
    return 0;
}