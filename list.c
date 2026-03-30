// ***
// *** You MUST modify this file
// ***

#include "list.h"

static int countTurns(const char* path) {
    if (path == NULL || *path == '\0') {
        return 0;
    }
    int turns = 0;
    for (int i = 0; path[i+1] != '\0'; i++) {
        if (path[i] != path[i+1]) {
            turns++;
        }
    }
    return turns;
}

static int comparePaths(const char* p1, const char* p2) {
    int len1 = strlen(p1);
    int len2 = strlen(p2);
    if (len1 != len2) {
        return len1 - len2;
    }
    int turns1 = countTurns(p1);
    int turns2 = countTurns(p2);
    if (turns1 != turns2) {
        return turns1 - turns2;
    }
    return strcmp(p1, p2);
}

/** INTERFACE FUNCTIONS **/

PathLL* buildPaths() {
    PathLL* retval = malloc(sizeof(PathLL));
    retval->head = NULL;
    return retval;
}

// Read the comments in list.h to understand what you need to implement
// for each function.
// Remember to check for memory leak.

void freePaths(PathLL* p) {
    // Remove all nodes from a linked list, deallocate the PathLL structure.
    if (p != NULL) {
        PathNode* curr = p->head;
        while (curr != NULL) {
            PathNode* next = curr->next;
            freeNode(curr);
            curr = next;
        }
        free(p);
    }
}

PathNode* buildNode(char* path) {
    // Allocate a new PathNode with path as its data, return the address.

    // WARNING: don't forget to use strcpy to copy path into the new node.
    // Don't just set them equal, otherwise if the input path changes the node
    // will have the wrong path.

    if (path == NULL) {
        return NULL;
    }
    PathNode* node = malloc(sizeof(PathNode));
    if (node == NULL) {
        return NULL;
    }
    node->path = malloc(strlen(path) + 1);
    if (node->path == NULL) {
        free(node);
        return NULL;
    }
    strcpy(node->path, path);
    node->next = NULL;
    return node;
}

void freeNode(PathNode* p) {
    // Deallocate a pathNode
    if (p != NULL) {
        if (p->path != NULL) {
            free(p->path);
        }
        free(p);
    }
}

bool addNode(PathLL* paths, char* path) {
    // Add a path to the list of paths
    if (paths == NULL || path == NULL) {
        return false;
    }
    PathNode* newNode = buildNode(path);
    if (newNode == NULL) {
        return false;
    }
    PathNode* curr = paths->head;
    PathNode* prev = NULL;
    while (curr != NULL) {
        if (comparePaths(newNode->path, curr->path) < 0) {
            break;
        }
        prev = curr;
        curr = curr->next;
    }
    if (prev == NULL) {
        newNode->next = paths->head;
        paths->head = newNode;
    } else {
        newNode->next = curr;
        prev->next = newNode;
    }
    return true;
}

bool removeNode(PathLL* paths, char* path) {
    // Remove a node from the list with the specified path
    if (paths == NULL || path == NULL) {
        return false;
    }
    PathNode* curr = paths->head;
    PathNode* prev = NULL;
    while (curr != NULL) {
        if (strcmp(curr->path, path) == 0) {
            if (prev == NULL) {
                paths->head = curr->next;
            } else {
                prev->next = curr->next;
            }
            freeNode(curr);
            return true;
        }
        prev = curr;
        curr = curr->next;
    }
    return false;
}

bool containsNode(PathLL* paths, char* path) {
    // Return true if path exists in the list
    if (paths == NULL || path == NULL) {
        return false;
    }
    PathNode* curr = paths->head;
    while (curr != NULL) {
        if (strcmp(curr->path, path) == 0) {
            return true;
        }
        curr = curr->next;
    }
    return false;
}

void printPaths(PathLL* paths, FILE* fptr) {
    PathNode* curr = paths->head;
    int i = 0;
    while (curr != NULL) {
        fprintf(fptr, "Path %2d: %s\n", i, curr->path);
        i++;
        curr = curr->next;
    }
}
