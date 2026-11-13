#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <emscripten.h>

typedef struct Node {
    int roll;
    char name[100];
    int marks;
    struct Node *next;
} Node;

static Node *head = NULL;
static int editingRoll = -1;
static Node *foundNode = NULL;
static Node *iterCurrent = NULL;

static int is_blank_or_empty(const char *str) {
    if (!str) return 1;
    while (*str) {
        if (!isspace((unsigned char)*str)) return 0;
        str++;
    }
    return 1;
}

static void insertSorted(Node *node) {
    if (head == NULL || node->roll < head->roll) {
        node->next = head;
        head = node;
        return;
    }
    Node *curr = head;
    while (curr->next != NULL && curr->next->roll < node->roll) {
        curr = curr->next;
    }
    node->next = curr->next;
    curr->next = node;
}

EMSCRIPTEN_KEEPALIVE
Node* findNode(int roll) {
    Node *current = head;
    while (current != NULL) {
        if (current->roll == roll) return current;
        current = current->next;
    }
    return NULL;
}

EMSCRIPTEN_KEEPALIVE
int saveStudent(int roll, const char *name, int marks, int marksEmpty) {
    if (roll <= 0 || is_blank_or_empty(name) || marksEmpty) return -1;
    if (marks < 0 || marks > 100) return -2;

    if (editingRoll != -1) {
        Node *node = findNode(editingRoll);
        if (!node) return -1;
        if (roll != editingRoll && findNode(roll) != NULL) return -3;

        if (roll != editingRoll) {
            if (head == node) {
                head = node->next;
            } else {
                Node *curr = head;
                while (curr && curr->next != node) curr = curr->next;
                if (curr) curr->next = node->next;
            }
            node->roll = roll;
            node->next = NULL;
            insertSorted(node);
        }

        strncpy(node->name, name, sizeof(node->name) - 1);
        node->name[sizeof(node->name) - 1] = '\0';
        node->marks = marks;

        editingRoll = -1;
        foundNode = NULL;
        return 1;
    }

    if (findNode(roll) != NULL) return -3;

    Node *newNode = (Node *)malloc(sizeof(Node));
    if (!newNode) return -1;

    newNode->roll = roll;
    strncpy(newNode->name, name, sizeof(newNode->name) - 1);
    newNode->name[sizeof(newNode->name) - 1] = '\0';
    newNode->marks = marks;
    newNode->next = NULL;

    insertSorted(newNode);
    return 0;
}

EMSCRIPTEN_KEEPALIVE
void resetForm(void) {
    editingRoll = -1;
}

EMSCRIPTEN_KEEPALIVE
int startEdit(int roll) {
    Node *node = findNode(roll);
    if (!node) return 0;
    editingRoll = roll;
    foundNode = node;
    return 1;
}

EMSCRIPTEN_KEEPALIVE
int deleteStudent(int roll) {
    if (head == NULL) return 0;

    Node *toDelete = NULL;
    if (head->roll == roll) {
        toDelete = head;
        head = head->next;
    } else {
        Node *current = head;
        while (current->next != NULL) {
            if (current->next->roll == roll) {
                toDelete = current->next;
                current->next = current->next->next;
                break;
            }
            current = current->next;
        }
    }

    if (toDelete != NULL) {
        if (foundNode == toDelete) foundNode = NULL;
        if (iterCurrent == toDelete) iterCurrent = NULL;
        free(toDelete);
        if (editingRoll == roll) editingRoll = -1;
        return 1;
    }
    return 0;
}

EMSCRIPTEN_KEEPALIVE
void clearAll(void) {
    Node *current = head;
    while (current != NULL) {
        Node *temp = current;
        current = current->next;
        free(temp);
    }
    head = NULL;
    editingRoll = -1;
    foundNode = NULL;
    iterCurrent = NULL;
}

EMSCRIPTEN_KEEPALIVE
int getCount(void) {
    int count = 0;
    Node *current = head;
    while (current != NULL) {
        count++;
        current = current->next;
    }
    return count;
}

EMSCRIPTEN_KEEPALIVE
void iterStart(void) {
    iterCurrent = head;
}

EMSCRIPTEN_KEEPALIVE
int iterHasNext(void) {
    return iterCurrent != NULL ? 1 : 0;
}

EMSCRIPTEN_KEEPALIVE
void iterAdvance(void) {
    if (iterCurrent != NULL) iterCurrent = iterCurrent->next;
}

EMSCRIPTEN_KEEPALIVE
int iterRoll(void) {
    return iterCurrent ? iterCurrent->roll : 0;
}

EMSCRIPTEN_KEEPALIVE
const char* iterName(void) {
    return iterCurrent ? iterCurrent->name : "";
}

EMSCRIPTEN_KEEPALIVE
int iterMarks(void) {
    return iterCurrent ? iterCurrent->marks : 0;
}

EMSCRIPTEN_KEEPALIVE
int searchStudent(int roll) {
    foundNode = findNode(roll);
    return foundNode != NULL ? 1 : 0;
}

EMSCRIPTEN_KEEPALIVE
const char* getFoundName(void) {
    return foundNode ? foundNode->name : "";
}

EMSCRIPTEN_KEEPALIVE
int getFoundMarks(void) {
    return foundNode ? foundNode->marks : 0;
}

EMSCRIPTEN_KEEPALIVE
int getFoundRoll(void) {
    return foundNode ? foundNode->roll : 0;
}

EMSCRIPTEN_KEEPALIVE
int getEditingRoll(void) {
    return editingRoll;
}
