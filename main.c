#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX 100

typedef struct {
    int roll;
    char name[50];
    float marks;
} Student;

typedef struct Node {
    Student data;
    struct Node *left, *right;
} Node;

Node *root = NULL;

// Create BST node
Node* createNode(Student s) {
    Node *newNode = (Node*)malloc(sizeof(Node));

    if (newNode == NULL) {
        printf("Memory allocation failed!\n");
        exit(1);
    }

    newNode->data = s;
    newNode->left = newNode->right = NULL;
    return newNode;
}

// BST Search
Node* searchBST(Node *node, int roll) {
    if (node == NULL || node->data.roll == roll)
        return node;

    if (roll < node->data.roll)
        return searchBST(node->left, roll);

    return searchBST(node->right, roll);
}

// Insert Student
Node* insert(Node *node, Student s) {
    if (node == NULL)
        return createNode(s);

    if (s.roll < node->data.roll)
        node->left = insert(node->left, s);
    else if (s.roll > node->data.roll)
        node->right = insert(node->right, s);
    else
        printf("Roll number already exists!\n");

    return node;
}

// Display student
void showStudent(Student s) {
     printf("\nName        : %s", s.name);
    printf("\nRoll Number : %d", s.roll);
    printf("\nMarks       : %.2f\n", s.marks);
}

// Inorder Traversal
void inorder(Node *node) {
    if (node == NULL)
        return;

    inorder(node->left);
    showStudent(node->data);
    inorder(node->right);
}

// Count students
int countStudents(Node *node) {
    if (node == NULL)
        return 0;

    return 1 + countStudents(node->left)
             + countStudents(node->right);
}

// Copy BST into array
void copyToArray(Node *node, Student arr[], int *index) {
    if (node == NULL)
        return;

    copyToArray(node->left, arr, index);
    arr[(*index)++] = node->data;
    copyToArray(node->right, arr, index);
}

// Binary Search
void binarySearch(Student arr[], int n, int roll) {
    int low = 0, high = n - 1;

    while (low <= high) {
        int mid = low + (high - low) / 2;

        if (arr[mid].roll == roll) {
            printf("\nStudent Found using Binary Search!");
            showStudent(arr[mid]);
            return;
        }

        if (arr[mid].roll < roll)
            low = mid + 1;
        else
            high = mid - 1;
    }

    printf("\nStudent not found!\n");
}

// Find minimum node
Node* findMin(Node *node) {
    while (node && node->left)
        node = node->left;

    return node;
}

// Delete Student
Node* deleteStudent(Node *node, int roll) {
    if (node == NULL)
        return NULL;

    if (roll < node->data.roll)
        node->left = deleteStudent(node->left, roll);

    else if (roll > node->data.roll)
        node->right = deleteStudent(node->right, roll);

    else {
        if (node->left == NULL) {
            Node *temp = node->right;
            free(node);
            return temp;
        }

        if (node->right == NULL) {
            Node *temp = node->left;
            free(node);
            return temp;
        }

        Node *temp = findMin(node->right);
        node->data = temp->data;
        node->right = deleteStudent(node->right,
                                    temp->data.roll);
    }

    return node;
}

// Update student
void updateStudent(int roll) {
    Node *temp = searchBST(root, roll);

    if (temp == NULL) {
        printf("\nStudent not found!\n");
        return;
    }

    printf("Enter New Name: ");
    scanf(" %49[^\n]", temp->data.name);

    printf("Enter New Marks: ");
    scanf("%f", &temp->data.marks);

    printf("\nRecord Updated Successfully!\n");
}

// Free memory
void freeTree(Node *node) {
    if (node == NULL)
        return;

    freeTree(node->left);
    freeTree(node->right);
    free(node);
}

// Main Function
int main() {
    int choice, roll;
    Student s, arr[MAX];

    do {
        printf("\n====================================");
        printf("\n    STUDENT RECORD SEARCH ENGINE");
        printf("\n====================================");
        printf("\n1. Add Student");
        printf("\n2. Display All Students");
        printf("\n3. Search Student (BST)");
        printf("\n4. Search Student (Binary Search)");
        printf("\n5. Update Student");
        printf("\n6. Delete Student");
        printf("\n7. Exit");

        printf("\nEnter Your Choice: ");

        if (scanf("%d", &choice) != 1) {
            printf("Invalid input!\n");
            while (getchar() != '\n');
            continue;
        }

        switch (choice) {
            case 1:
                printf("Enter Roll Number: ");
                scanf("%d", &s.roll);

                printf("Enter Student Name: ");
                scanf(" %49[^\n]", s.name);

                printf("Enter Marks: ");
                scanf("%f", &s.marks);

                if (s.roll <= 0 || s.marks < 0 ||
                    s.marks > 100) {
                    printf("Invalid student details!\n");
                    break;
                }

                if (searchBST(root, s.roll) != NULL) {
                    printf("Roll number already exists!\n");
                    break;
                }

                root = insert(root, s);
                printf("\nStudent Added Successfully!\n");
                break;

            case 2:
                if (root == NULL)
                    printf("\nNo Student Records!\n");
                else {
                    printf("\n--- ALL STUDENT RECORDS ---\n");
                    inorder(root);
                }
                break;

            case 3:
                printf("Enter Roll Number to Search: ");
                scanf("%d", &roll);

                {
                    Node *result = searchBST(root, roll);

                    if (result != NULL) {
                        printf("\nStudent Found using BST!");
                        showStudent(result->data);
                    } else {
                        printf("\nStudent Not Found!\n");
                    }
                }
                break;

            case 4: {
                int n = countStudents(root);

                if (n == 0) {
                    printf("\nNo Student Records!\n");
                    break;
                }

                if (n > MAX) {
                    printf("\nMaximum record limit exceeded!\n");
                    break;
                }

                int index = 0;
                copyToArray(root, arr, &index);

                printf("Enter Roll Number to Search: ");
                scanf("%d", &roll);

                binarySearch(arr, n, roll);
                break;
            }

            case 5:
                printf("Enter Roll Number to Update: ");
                scanf("%d", &roll);
                updateStudent(roll);
                break;

            case 6:
                printf("Enter Roll Number to Delete: ");
                scanf("%d", &roll);

                if (searchBST(root, roll) == NULL)
                    printf("\nStudent Not Found!\n");
                else {
                    root = deleteStudent(root, roll);
                    printf("\nStudent Deleted Successfully!\n");
                }
                break;

            case 7:
                printf("\nThank You for Using Student Record System!\n");
                break;

            default:
                printf("\nInvalid Choice!\n");
        }

    } while (choice != 7);

    freeTree(root);
    return 0;
}